#ifndef _TRACK_CHUNK_HPP_
#define _TRACK_CHUNK_HPP_

#include <cstdint>
#include <ostream>
#include <vector>

#include "event/event.hpp"

namespace midi
{

    // We store the notes events in a different format internally because it's a pain to edit otherwise
    struct Note
    {
        uint8_t channel;
        uint8_t note;
        uint8_t velocity;
        uint32_t startTick;
        uint32_t durationTicks = 0;

        friend std::ostream& operator<<(std::ostream& out, const Note& note);
    };

    struct TrackEvent
    {
        // a variable length quantity, (1 to 4 bytes) denoting the time which it should be played.
        uint32_t absoluteTime;
        // 2 or more bytes describing the event, of which there are three main types : MIDI, SysEx and Meta.
        Event event;

        friend std::ostream& operator<<(std::ostream& out, const TrackEvent& event);
    };


    /*
     * Track chunks (identifier = MTrk) contain a sequence of time-ordered events (MIDI and/or sequencer-specific data),
     * each of which has a delta time value associated with it - i.e. the amount of time (specified in tickdiv units)
     * since the previous event.
     */
    class TrackChunk
    {
    public:
        const std::vector<Note>& GetNotes() const;
        const std::vector<TrackEvent>& GetOtherEvents() const;

        void AddNote(const Note& note);
        void AddEvent(uint32_t absoluteTime, Event event);

        friend std::ostream& operator<<(std::ostream& out, const TrackChunk& chunk);

    private:
        // These both represent the events, they dont need to be sorted here.
        std::vector<Note> m_notes;
        std::vector<TrackEvent> m_otherEvents; // This won't contain any event related to note events
    };

    void Serialize(const TrackEvent& e, uint32_t deltaTime, std::vector<uint8_t>& output);

    // When serializing the events, we will create the MIDI events for the notes, add then with the other events and
    // sort every events before serializing. This should work.
    void Serialize(const TrackChunk& chunk, std::vector<uint8_t>& output);

} // namespace midi

#endif /* _TRACK_CHUNK_HPP_ */

