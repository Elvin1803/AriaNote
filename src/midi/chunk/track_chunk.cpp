#include "track_chunk.hpp"

#include "event/meta_event.hpp"
#include "event/midi_event.hpp"
#include "midi/midi_utils.hpp"

namespace midi
{

    const std::vector<Note>& TrackChunk::GetNotes() const
    {
        return m_notes;
    }

    const std::vector<TrackEvent>& TrackChunk::GetOtherEvents() const
    {
        return m_otherEvents;
    }

    void TrackChunk::AddNote(const Note& note)
    {
        m_notes.push_back(note);
    }

    void TrackChunk::AddEvent(uint32_t absoluteTime, Event event)
    {
        m_otherEvents.emplace_back(absoluteTime, std::move(event));
    }

    void Serialize(const TrackEvent& e, uint32_t deltaTime, std::vector<uint8_t>& output)
    {
        WriteVlq(deltaTime, output);
        Serialize(e.event, output);
    }

    void Serialize(const TrackChunk& chunk, std::vector<uint8_t>& output)
    {
        // We have to create the real Events
        auto events = chunk.GetOtherEvents();
        for (const auto& note : chunk.GetNotes())
        {
            events.push_back({note.startTick,
                              Event(NoteOnEvent{note.channel, note.note, note.velocity})});

            const uint32_t duration = std::max<uint32_t>(note.durationTicks, 1);
            events.push_back({note.startTick + duration,
                              Event(NoteOffEvent{note.channel, note.note, 0})}); // always a velocity of 0 for NoteOff
        }

        // Once the events are all created, we need to sort them based on their timing and types
        auto priority = [](const Event& e) {
            if (TryGetEventAsType<NoteOffEvent>(e)) return 0; // NoteOff first
            if (TryGetEventAsType<NoteOnEvent>(e))  return 2; // NoteOn last
            return 1;                                         // The other events are between
        };

        std::stable_sort(events.begin(), events.end(), [&](const TrackEvent& a, const TrackEvent& b) {
            if (a.absoluteTime != b.absoluteTime)
            {
                return a.absoluteTime < b.absoluteTime;
            }

            return priority(a.event) < priority(b.event);
        });

        std::vector<uint8_t> temp;
        uint32_t previousTime = 0;
        for (const auto& e : events)
        {
            Serialize(e, e.absoluteTime - previousTime, temp);
            previousTime = e.absoluteTime;
        }

        // Write EndOfTrack event
        WriteVlq(0, temp);
        Serialize(EndOfTrackEvent{}, temp);

        // We can now serialize the Track Chunk
        output.push_back('M');
        output.push_back('T');
        output.push_back('r');
        output.push_back('k');
        WriteU32(static_cast<uint32_t>(temp.size()), output);
        output.insert(output.end(), temp.begin(), temp.end());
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
