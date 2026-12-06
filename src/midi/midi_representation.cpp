#include "midi_representation.hpp"

#include "midi_format.hpp"
#include "midi_parser.hpp"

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
        ByteReader midiReader(file);

        LOG_TRACE("Parsing Header Chunk");
        m_headerChunk = parser::ParseHeader(midiReader);
        LOG_TRACE(m_headerChunk);

        uint16_t currentTrackNb = 0;
        while (currentTrackNb < m_headerChunk.GetNumberOfTracks())
        {
            auto isValidTrack = midiReader.ConsumeIdentifier(s_trackIdentifier);
            auto chunkLen = midiReader.u32();

            if (!isValidTrack)
            {
                LOG_WARN("Could not recognize chunk type, skipping {} bytes", chunkLen);
                midiReader.Skip(chunkLen);
                continue;
            }

            LOG_TRACE("Parsing Track Chunk {}", currentTrackNb);
            auto chunkEndPos = midiReader.GetCursorPos() + chunkLen;
            m_trackChunks.push_back(parser::ParseTrack(midiReader, chunkEndPos));
            LOG_TRACE(m_trackChunks.back());
            currentTrackNb++;
        }
    }

} // namespace midi
