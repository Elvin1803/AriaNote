#include "header_chunk.hpp"

#include "midi/midi_utils.hpp"

namespace midi
{

    const uint16_t HeaderChunk::GetFormat() const
    {
        return m_format;
    }

    const uint16_t HeaderChunk::GetNumberOfTracks() const
    {
        return m_ntracks;
    }

    const TickDivision HeaderChunk::GetTickdiv() const
    {
        return m_tickdiv;
    }

    void HeaderChunk::SetFormat(uint16_t format)
    {
        m_format = format;
    }

    void HeaderChunk::SetNumberOfTracks(uint16_t ntracks)
    {
        m_ntracks = ntracks;
    }

    void HeaderChunk::SetTickdiv(TickDivision tickdiv)
    {
        m_tickdiv = tickdiv;
    }

    void Serialize(const MetricalTiming& t, std::vector<uint8_t>& output)
    {
        LOG_WARN("MetricalTiming::Serialize not implemented");
    }

    void Serialize(const TimeCodeTiming& t, std::vector<uint8_t>& output)
    {
        LOG_WARN("TimeCode::Serialize not implemented");
    }

    void Serialize(const HeaderChunk& chunk, std::vector<uint8_t>& output)
    {
        LOG_WARN("HeaderChunk::Serialize not implemented");
    }

    std::ostream& operator<<(std::ostream& out, const MetricalTiming& t)
    {
        out << "MetricalTiming: {ticksPerQuarterNote: " << t.ticksPerQuarterNote << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const TimeCodeTiming& t)
    {
        out << "MetricalTiming: {fps: " << static_cast<int>(t.fps)
            << ", subframeResolution: " << static_cast<int>(t.subframeResolution) << "}";

        return out;
    }

    std::ostream& operator<<(std::ostream& out, const HeaderChunk& chunk)
    {
        out << "Header Chunk: {Format: " << chunk.GetFormat()
            << ", Number of tracks: " << chunk.GetNumberOfTracks()
            << ", " << chunk.GetTickdiv() << "}";

        return out;
    }

} // namespace midi
