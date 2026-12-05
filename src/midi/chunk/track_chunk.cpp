#include "track_chunk.hpp"

namespace midi
{

    void TrackEvent::Serialize(std::vector<uint8_t>& output) const
    {
        LOG_WARN("TrackEvent::Serialize not implemented");
    }

    void TrackChunk::PushEvent(uint32_t deltaTime, std::unique_ptr<Event> event)
    {
        m_events.emplace_back(deltaTime, std::move(event));
    }

    void TrackChunk::Serialize(std::vector<uint8_t>& output) const
    {
        LOG_WARN("TrackChunk::Serialize not implemented");
    }

} // namespace midi
