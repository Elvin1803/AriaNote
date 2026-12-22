#include "midi_representation.hpp"

#include "midi_format.hpp"
#include "midi_parser.hpp"

namespace midi
{

    MidiRepresentation::MidiRepresentation() {}

    MidiRepresentation::MidiRepresentation(ByteReader& midiReader)
    {
        FromBytes(midiReader);
    }

    MidiRepresentation::MidiRepresentation(const std::string& file)
    {
        ByteReader midiReader(file);
        FromBytes(midiReader);
    }

    void MidiRepresentation::FromBytes(ByteReader& midiReader)
    {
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

    const HeaderChunk& MidiRepresentation::GetHeaderChunk() const
    {
        return m_headerChunk;
    }

    const std::vector<TrackChunk>& MidiRepresentation::GetTrackChunks() const
    {
        return m_trackChunks;
    }

    void Serialize(const MidiRepresentation& rep, std::vector<uint8_t>& output)
    {
        Serialize(rep.GetHeaderChunk(), output);
        for (const auto& track : rep.GetTrackChunks())
        {
            Serialize(track, output);
        }
    }

} // namespace midi
