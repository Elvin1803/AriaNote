#include "midi_parser.hpp"

#include "chunk/event/meta_event.hpp"
#include "chunk/event/midi_event.hpp"
#include "chunk/event/sysex_event.hpp"
#include "chunk/track_chunk.hpp"
#include "midi_format.hpp"
#include "midi_utils.hpp"

namespace midi {
namespace parser {

    HeaderChunk ParseHeader(ByteReader& midiReader)
    {
        if (!midiReader.ConsumeIdentifier(s_headerIdentifier))
        {
            throw std::runtime_error("Not a MIDI file! (Missing Header Chunk)");
        }
        auto headerLen = midiReader.u32();
        if (headerLen < 6)
        {
            throw std::runtime_error("Invalid MIDI file: Header length must be more than 6 bytes");
        }

        auto formatType = midiReader.u16();
        HeaderChunk headerChunk;
        headerChunk.SetFormat(formatType);
        if (formatType > 2)
        {
            throw std::runtime_error("Invalid MIDI file: Invalid format type");
        }

        auto ntracks = midiReader.u16();
        headerChunk.SetNumberOfTracks(ntracks);
        if (ntracks == 0)
        {
            throw std::runtime_error("Invalid MIDI file: No tracks");
        }

        if (formatType == 0 && ntracks != 1)
        {
            throw std::runtime_error("Invalid MIDI file: Format type is 0, but more than 1 track were found");
        }

        auto tickdiv = midiReader.u16();
        if ((tickdiv & 0x8000) == 0) // Metrical timing
        {
            auto ticksPerQuarterNote = static_cast<uint16_t>(tickdiv & 0x7FFF);
            if (ticksPerQuarterNote == 0)
            {
                throw std::runtime_error("Invalid MIDI file: Invalid ticks per quarter note");
            }
            headerChunk.SetTickdiv(MetricalTiming{ticksPerQuarterNote});
        }
        else // Timecode timing
        {
            // fps uses 2's complement notation
            auto fpsSigned = static_cast<int8_t>((tickdiv >> 8) & 0xFF);
            auto fps       = static_cast<uint8_t>(-fpsSigned); // fpsSigned is garanteed to be negative
            if (fps != 24 && fps != 25 && fps != 29 && fps != 30)
            {
                throw std::runtime_error("Invalid MIDI file: fps doesn't respect the SMPTE standards");
            }

            auto subframeResolution = static_cast<uint8_t>(tickdiv & 0xFF);
            if (subframeResolution == 0)
            {
                throw std::runtime_error("Invalid MIDI file: Invalid subframe resolution");
            }
            headerChunk.SetTickdiv(TimeCodeTiming{fps, subframeResolution});
        }

        midiReader.Skip(headerLen - 6);

        return headerChunk;
    }

    TrackChunk ParseTrack(ByteReader& midiReader, uint32_t chunkEndPos)
    {
        std::vector<TrackEvent> events;
        // Parse all the events
        uint8_t runningStatus = 0;
        uint32_t absoluteTime = 0;
        while (midiReader.GetCursorPos() < chunkEndPos)
        {
            absoluteTime += midiReader.vlq();

            events.push_back({absoluteTime, ParseEvent(midiReader, runningStatus)});
        }

        return BuildTrackChunk(events);
    }

    TrackChunk BuildTrackChunk(const std::vector<TrackEvent>& events)
    {
        TrackChunk chunk;
        // I don't expect a lot of pending notes at the same time so a vector is fine nano desu
        std::vector<Note> pendingNotes;

        for (const auto& event : events)
        {
            // Since we can add notes after the EOT we get here, I don't think we should include it here
            if (TryGetEventAsType<EndOfTrackEvent>(event.event))
            {
                continue;
            }

            auto on  = TryGetEventAsType<NoteOnEvent>(event.event);
            auto off = TryGetEventAsType<NoteOffEvent>(event.event);

            // We push a note. A noteOn event with 0 velocity is the same as a NoteOff event
            if (on && on->velocity > 0)
            {
                pendingNotes.push_back({on->channel, on->note, on->velocity, event.absoluteTime});
                continue;
            }

            // This will be considered as a NoteOff Event (on->velocity == 0 means the note is off anyway)
            if (on || off)
            {
                const uint8_t channel = on ? on->channel : off->channel;
                const uint8_t note    = on ? on->note : off->note;

                auto it = std::find_if(pendingNotes.begin(), pendingNotes.end(),
                                       [&](const Note& n) { return n.channel == channel && n.note == note; });

                if (it != pendingNotes.end())
                {
                    it->durationTicks = event.absoluteTime - it->startTick;
                    chunk.AddNote(*it);
                    pendingNotes.erase(it);
                }
                else
                {
                    LOG_WARN("NoteOffEvent without a previous NoteOnEvent !");
                }

                continue;
            }

            chunk.AddEvent(event.absoluteTime, event.event);
        }

        if (!pendingNotes.empty())
        {
            LOG_WARN("The MIDI file had opened notes that aren't stopped. They are ignored...");
        }

        return chunk;
    }

    Event ParseEvent(ByteReader& midiReader, uint8_t& runningStatus)
    {
        auto statusByte = midiReader.Peek();

        /*
         * If the first (status) byte is less than 128 (hex 80), this implies that running status is in effect, and
         * that this byte is actually the first data byte (the status carrying over from the previous MIDI event).
         * This can only be the case if the immediately previous event was also a MIDI event, i.e. SysEx and Meta
         * events interrupt (clear) running status.
         */
        if (statusByte < 0x80)
        {
            if (runningStatus == 0) // cleared running status is invalid in this case
            {
                throw std::runtime_error("Invalid MIDI file: Encountered an invalid event");
            }
            statusByte = runningStatus;
        }
        else
        {
            midiReader.Skip(1); // We can just ignore the status byte as we already have it
        }

        if (statusByte == 0xFF)
        {
            runningStatus = 0;
            return ParseMetaEvent(midiReader);
        }

        if (statusByte == 0xF0 || statusByte == 0xF7)
        {
            runningStatus = 0;
            return ParseSysExEvent(midiReader, statusByte);
        }

        // It means we are parsing a MIDI event. It that case, the running status is set:
        runningStatus = statusByte;
        return ParseMidiEvent(midiReader, statusByte);
    }

    std::optional<Event> ParseLiveEvent(ByteReader& midiReader)
    {
        try
        {
            auto statusByte = midiReader.u8();

            if (statusByte == 0xFF)
            {
                return ParseMetaEvent(midiReader);
            }

            if (statusByte == 0xF0 || statusByte == 0xF7)
            {
                LOG_WARN("SysEx events are ignored while parsing live messages");
                return std::nullopt;
            }

            return ParseMidiEvent(midiReader, statusByte);
        }
        catch (const std::exception& e)
        {
            LOG_WARN("Could not parse live message: {}", e.what());
            return std::nullopt;
        }
    }

    Event ParseMidiEvent(ByteReader& midiReader, uint8_t statusByte)
    {
        uint8_t channel = statusByte & 0x0F;

        uint8_t val1 = midiReader.u8();

        switch (static_cast<MidiEventType>(statusByte & 0xF0))
        {
        case MidiEventType::NoteOff:
            return NoteOffEvent{channel, val1, midiReader.u8()};
        case MidiEventType::NoteOn:
            return NoteOnEvent{channel, val1, midiReader.u8()};
        case MidiEventType::PolyPressure:
            return PolyphonicPressureEvent{channel, val1, midiReader.u8()};
        case MidiEventType::ControlChange:
            return ControllerChangeEvent{channel, val1, midiReader.u8()};
        case MidiEventType::ProgramChange:
            return ProgramChangeEvent{channel, val1};
        case MidiEventType::ChannelPressure:
            return ChannelPressureEvent{channel, val1};
        case MidiEventType::PitchBend:
            return PitchBendEvent{channel, static_cast<uint16_t>((midiReader.u8() << 7) | val1)};
        default:
            throw std::runtime_error("Invalid MIDI file: Invalid MIDI event");
        }
    }

    Event ParseSysExEvent(ByteReader& midiReader, uint8_t statusByte)
    {
        const uint32_t length = midiReader.vlq();
        auto data = midiReader.GetBytes(length);

        return SysExEvent{statusByte, std::string(data.begin(), data.end())};
    }

    Event ParseMetaEvent(ByteReader& midiReader)
    {
        const uint8_t type = midiReader.u8();
        const uint32_t length = midiReader.vlq();

        auto data = midiReader.GetBytes(length);

        switch (static_cast<MetaEventType>(type))
        {
        case MetaEventType::SequenceNumber:
            if (length == 2)
            {
                return SequenceNumberEvent{static_cast<uint16_t>((data[0] << 8) | data[1])};
            }
            break;

        // All text events
        case MetaEventType::Text:
            return TextEvent{std::string(data.begin(), data.end())};
        case MetaEventType::Copyright:
            return CopyrightEvent{std::string(data.begin(), data.end())};
        case MetaEventType::TrackName:
            return TrackNameEvent{std::string(data.begin(), data.end())};
        case MetaEventType::InstrumentName:
            return InstrumentNameEvent{std::string(data.begin(), data.end())};
        case MetaEventType::Lyric:
            return LyricEvent{std::string(data.begin(), data.end())};
        case MetaEventType::Marker:
            return MarkerEvent{std::string(data.begin(), data.end())};
        case MetaEventType::CuePoint:
            return CuePointEvent{std::string(data.begin(), data.end())};
        case MetaEventType::ProgramName:
            return ProgramNameEvent{std::string(data.begin(), data.end())};
        case MetaEventType::DeviceName:
            return DeviceNameEvent{std::string(data.begin(), data.end())};

        case MetaEventType::ChannelPrefix:
            if (length == 1)
            {
                return ChannelPrefixEvent{data[0]};
            }
            break;

        case MetaEventType::MidiPort:
            if (length == 1)
            {
                return MidiPortEvent{data[0]};
            }
            break;

        case MetaEventType::EndOfTrack:
            if (length == 0)
            {
                return EndOfTrackEvent{};
            }
            break;

        case MetaEventType::SetTempo:
            if (length == 3)
            {
                return SetTempoEvent{static_cast<uint32_t>((data[0] << 16) | (data[1] << 8) | data[2])};
            }
            break;

        case MetaEventType::SmpteOffset:
            if (length == 5)
            {
                return SmpteOffsetEvent{data[0], data[1], data[2], data[3], data[4]};
            }
            break;

        case MetaEventType::TimeSignature:
            if (length == 4)
            {
                return TimeSignatureEvent{data[0], data[1], data[2], data[3]};
            }
            break;

        case MetaEventType::KeySignature:
            if (length == 2)
            {
                return KeySignatureEvent{static_cast<int8_t>(data[0]), data[1] != 0};
            }
            break;

        case MetaEventType::SequencerSpecific:
            return SequencerSpecificEvent{std::move(data)};
        }

        return UnknownMetaEvent{static_cast<MetaEventType>(type), std::move(data)};
    }

} // namespace parser
} // namespace midi
