#include "track_chunk.hpp"

#include "midi/midi_utils.hpp"

namespace midi
{

    void TrackChunk::AddNote(const Note& note)
    {
        m_notes.push_back(note);
    }

    void TrackChunk::AddEvent(uint32_t absoluteTime, Event event)
    {
        m_otherEvents.emplace_back(absoluteTime, std::move(event));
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

    std::ostream& operator<<(std::ostream& out, const Note& note)
    {
        out << "Note: {channel: " << static_cast<int>(note.channel)
            << ", note: " << static_cast<int>(note.note)
            << ", velocity: " << static_cast<int>(note.velocity)
            << ", startTick: " << note.startTick
            << ", duration: " << note.durationTicks << "}";

        return out;
    }

    std::ostream& operator<<(std::ostream& out, const TrackChunk& chunk)
    {
        const auto& notes  = chunk.m_notes;
        const auto& events = chunk.m_otherEvents;

        out << "Track Chunk: {\n";

        // print the notes
        for (auto it = notes.begin(); it != notes.end(); it++)
        {
            if (it != notes.begin())
            {
                out << "\n";
            }
            out << *it;
        }
        out << "}\n";

        // Then print the other events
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
