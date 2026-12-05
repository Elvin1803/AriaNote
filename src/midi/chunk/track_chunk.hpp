#ifndef _TRACK_CHUNK_HPP_
#define _TRACK_CHUNK_HPP_

#include "event/Event.hpp"
#include "midi/ISerializable.hpp"

namespace midi
{

    /*
     * Track chunks (identifier = MTrk) contain a sequence of time-ordered events (MIDI and/or sequencer-specific data),
     * each of which has a delta time value associated with it - i.e. the amount of time (specified in tickdiv units)
     * since the previous event.
     */
    class TrackChunk final : public ISerializable
    {
    public:
        virtual void Serialize(std::vector<uint8_t>& output) const override;

    private:
        // a variable length quantity, (1 to 4 bytes) denoting the time since the previous event.
        uint32_t m_deltaTime;
        // 2 or more bytes describing the event, of which there are three main types : MIDI, SysEx and Meta.
        std::unique_ptr<Event> m_event;
    };

} // namespace midi

#endif /* _TRACK_CHUNK_HPP_ */

