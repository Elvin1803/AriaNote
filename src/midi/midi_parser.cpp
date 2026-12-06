#include "midi_parser.hpp"

#include "midi_format.hpp"

namespace midi::parser {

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
        TrackChunk chunk;
        // Parse all the events
        uint8_t runningStatus = 0;
        while (midiReader.GetCursorPos() < chunkEndPos)
        {
            uint32_t deltaTime = midiReader.vlq();

            chunk.PushEvent(deltaTime, ParseEvent(midiReader, runningStatus));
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
            return ParseSysExEvent(midiReader);
        }

        // It means we are parsing a MIDI event. It that case, the running status is set:
        runningStatus = statusByte;
        return ParseMidiEvent(midiReader, statusByte);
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

    Event ParseSysExEvent(ByteReader& midiReader)
    {
        // FIXME
        return {};
    }

    Event ParseMetaEvent(ByteReader& midiReader)
    {
        // FIXME
        uint8_t type = midiReader.u8();
        auto len = midiReader.vlq();

        midiReader.Skip(len);

        return {};
    }

}
