#include "header_chunk.hpp"

namespace midi
{

    void MetricalTiming::Serialize(std::vector<uint8_t>& output) const
    {
        LOG_WARN("MetricalTiming::Serialize not implemented");
    }

    void TimeCodeTiming::Serialize(std::vector<uint8_t>& output) const
    {
        LOG_WARN("TimeCode::Serialize not implemented");
    }

    void HeaderChunk::Serialize(std::vector<uint8_t>& output) const
    {
        LOG_WARN("HeaderChunk::Serialize not implemented");
    }

    uint16_t HeaderChunk::GetFormat()
    {
        return m_format;
    }

    uint16_t HeaderChunk::GetNumberOfTracks()
    {
        return m_ntracks;
    }

    const TickDivision* HeaderChunk::GetTickdiv()
    {
        return m_tickdiv.get();
    }

    void HeaderChunk::SetFormat(uint16_t format)
    {
        m_format = format;
    }

    void HeaderChunk::SetNumberOfTracks(uint16_t ntracks)
    {
        m_ntracks = ntracks;
    }

    void HeaderChunk::SetTickdiv(std::unique_ptr<TickDivision> tickdiv)
    {
        m_tickdiv = std::move(tickdiv);
    }

} // namespace midi
