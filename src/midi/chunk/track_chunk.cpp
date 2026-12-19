#include "track_chunk.hpp"

#include "midi/midi_utils.hpp"

namespace midi
{

    const std::vector<TrackEvent>& TrackChunk::GetEvents() const
    {
        return m_events;
    }

    void TrackChunk::PushEvent(uint32_t deltaTime, Event event)
    {
        m_events.emplace_back(deltaTime, std::move(event));
    }

    void Serialize(const TrackEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("TrackEvent::Serialize not implemented");
    }

    void Serialize(const TrackChunk& chunk, std::vector<uint8_t>& output)
    {
        LOG_WARN("TrackChunk::Serialize not implemented");
    }

    std::ostream& operator<<(std::ostream& out, const TrackEvent& event)
    {
        out << "Track Event: {absoluteTime: " << event.absoluteTime
            << ", Event: " << event.event << "}";

        return out;
    }

    std::ostream& operator<<(std::ostream& out, const TrackChunk& chunk)
    {
        const auto& events = chunk.GetEvents();
        out << "Track Chunk: {";
        for (auto it = events.begin(); it != events.end(); it++)
        {
            if (it != events.begin())
            {
                out << "\n";
            }
            out << *it;
        }
        out << "}";

        return out;
    }

} // namespace midi
