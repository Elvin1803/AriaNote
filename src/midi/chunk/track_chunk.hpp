#ifndef _TRACK_CHUNK_HPP_
#define _TRACK_CHUNK_HPP_

#include <cstdint>
#include <ostream>
#include <vector>

#include "event/event.hpp"

namespace midi
{

    struct TrackEvent
    {
        // a variable length quantity, (1 to 4 bytes) denoting the time since the previous event.
        // FIXME: If I want to edit the MIDI, I think I will need to store the absolute time instead
        uint32_t deltaTime;
        // 2 or more bytes describing the event, of which there are three main types : MIDI, SysEx and Meta.
        Event event;
    };


    /*
     * Track chunks (identifier = MTrk) contain a sequence of time-ordered events (MIDI and/or sequencer-specific data),
     * each of which has a delta time value associated with it - i.e. the amount of time (specified in tickdiv units)
     * since the previous event.
     */
    class TrackChunk
    {
    public:
        const std::vector<TrackEvent>& GetEvents() const;
        void PushEvent(uint32_t deltaTime, Event event);

    private:
        std::vector<TrackEvent> m_events;
    };

    void Serialize(const TrackEvent& e, std::vector<uint8_t>& output);
    void Serialize(const TrackChunk& chunk, std::vector<uint8_t>& output);

    std::ostream& operator<<(std::ostream& out, const TrackEvent& event);
    std::ostream& operator<<(std::ostream& out, const TrackChunk& chunk);

} // namespace midi

#endif /* _TRACK_CHUNK_HPP_ */

