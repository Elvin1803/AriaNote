#include "midi_representation.hpp"

#include "chunk/header_chunk.hpp"
#include "midi_utils.hpp"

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

} // namespace midi
