#include "midi_representation.hpp"

#include "chunk/event/midi_event.hpp"
#include "midi_format.hpp"

namespace midi {

    MidiRepresentation::MidiRepresentation() {}

    MidiRepresentation::MidiRepresentation(const std::string& file)
    {
        try
        {
            ParseFile(file);
        }
        catch (const std::runtime_error& e)
        {
            LOG_ERROR("Could not parse file: {}\nReason: {}", file, e.what());
        }
    }

    void MidiRepresentation::ParseFile(const std::string& file)
    {
        LOG_TRACE("Parsing file: {}", file);
        FileReader midiReader(file);

        LOG_TRACE("Parsing Header Chunk");
        ParseHeader(midiReader);
        LOG_TRACE(m_headerChunk);

        uint16_t currentTrackNb = 0;
        while (currentTrackNb < m_headerChunk.GetNumberOfTracks())
        {
            ParseTrack(midiReader, currentTrackNb);
            LOG_TRACE(m_trackChunks.back());
        }
    }

    void MidiRepresentation::ParseHeader(FileReader& midiReader)
    {
        if (!midiReader.ConsumeHeaderIdentifier())
        {
            throw std::runtime_error("Not a MIDI file! (Missing Header Chunk)");
        }
        auto headerLen = midiReader.u32();
        if (headerLen < 6)
        {
            throw std::runtime_error("Invalid MIDI file: Header length must be more than 6 bytes");
        }

        auto formatType = midiReader.u16();
        m_headerChunk.SetFormat(formatType);
        if (formatType > 2)
        {
            throw std::runtime_error("Invalid MIDI file: Invalid format type");
        }

        auto ntracks = midiReader.u16();
        m_headerChunk.SetNumberOfTracks(ntracks);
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
            auto ticksPerQuarterNote = (tickdiv & 0x7FFF);
            if (ticksPerQuarterNote == 0)
            {
                throw std::runtime_error("Invalid MIDI file: Invalid ticks per quarter note");
            }
            m_headerChunk.SetTickdiv(std::make_unique<MetricalTiming>(ticksPerQuarterNote));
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
            m_headerChunk.SetTickdiv(std::make_unique<TimeCodeTiming>(fps, subframeResolution));
        }

        midiReader.Skip(headerLen - 6);
    }

    void MidiRepresentation::ParseTrack(FileReader& midiReader, uint16_t& currentTrackNumber)
    {
        auto isValidTrack = midiReader.ConsumeTrackIdentifier();
        auto chunkLen = midiReader.u32();

        if (!isValidTrack)
        {
            LOG_WARN("Could not recognize chunk type, skipping {} bytes", chunkLen);
            midiReader.Skip(chunkLen);
            return;
        }

        LOG_TRACE("Parsing Track Chunk {}", currentTrackNumber);
        auto chunkEndPos = midiReader.GetCursorPos() + chunkLen;

        // Add a new track chunk
        m_trackChunks.emplace_back();
        // Parse all the events
        while (midiReader.GetCursorPos() < chunkEndPos)
        {
            uint32_t deltaTime = ParseVariableLengthQuantity(midiReader);

            m_trackChunks.back().PushEvent(deltaTime, ParseEvent(midiReader));
        }

        currentTrackNumber++;
    }

    std::unique_ptr<Event> MidiRepresentation::ParseEvent(FileReader& midiReader)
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
            if (m_runningStatus == 0) // cleared running status is invalid in this case
            {
                throw std::runtime_error("Invalid MIDI file: Encountered an invalid event");
            }
            statusByte = m_runningStatus;
        }
        else
        {
            midiReader.Skip(1); // We can just ignore the status byte as we already have it
        }

        if (statusByte == 0xFF)
        {
            m_runningStatus = 0;
            return ParseMetaEvent(midiReader);
        }

        if (statusByte == 0xF0 || statusByte == 0xF7)
        {
            m_runningStatus = 0;
            return ParseSysExEvent(midiReader);
        }

        // It means we are parsing a MIDI event. It that case, the running status is set:
        m_runningStatus = statusByte;
        return ParseMidiEvent(midiReader, statusByte);
    }

    std::unique_ptr<Event> MidiRepresentation::ParseMidiEvent(FileReader& midiReader, uint8_t statusByte)
    {
        uint8_t channel = statusByte & 0x0F;

        uint8_t val1 = midiReader.u8();

        switch (static_cast<MidiEventType>(statusByte & 0xF0))
        {
        case MidiEventType::NoteOff:
            return std::make_unique<NoteOffEvent>(channel, val1, midiReader.u8());
        case MidiEventType::NoteOn:
            return std::make_unique<NoteOnEvent>(channel, val1, midiReader.u8());
        case MidiEventType::PolyPressure:
            return std::make_unique<PitchBendEvent>(channel, val1, midiReader.u8());
        case MidiEventType::ControlChange:
            return std::make_unique<ControllerChangeEvent>(channel, val1, midiReader.u8());
        case MidiEventType::ProgramChange:
            return std::make_unique<ProgramChangeEvent>(channel, val1);
        case MidiEventType::ChannelPressure:
            return std::make_unique<ChannelPressureEvent>(channel, val1);
        case MidiEventType::PitchBend:
            return std::make_unique<PitchBendEvent>(channel, val1, midiReader.u8());
        default:
            throw std::runtime_error("Invalid MIDI file: Invalid MIDI event");
        }
    }

    std::unique_ptr<Event> MidiRepresentation::ParseSysExEvent(FileReader& midiReader)
    {
        // FIXME
        return nullptr;
    }

    std::unique_ptr<Event> MidiRepresentation::ParseMetaEvent(FileReader& midiReader)
    {
        // FIXME
        uint8_t type = midiReader.u8();
        auto len = ParseVariableLengthQuantity(midiReader);

        midiReader.Skip(len);

        return nullptr;
    }

    uint32_t MidiRepresentation::ParseVariableLengthQuantity(FileReader& midiReader)
    {
        uint32_t res = 0;
        for (int i = 0; i < 4; i++) // maximum 4 bytes for the delta time.
        {
            uint8_t byte = midiReader.u8();
            res = (res << 7) | (byte & 0x7F);
            if ((byte & 0x80) == 0) // means it's the final byte of the VLQ
            {
                return res;
            }
        }

        // If we reach this, it means the VLQ is more than 4 bytes, which is not allowed in MIDI
        throw std::runtime_error("Invalid MIDI file: Invalid VLQ");
    }

} // namespace midi
