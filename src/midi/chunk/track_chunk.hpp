#ifndef _TRACK_CHUNK_HPP_
#define _TRACK_CHUNK_HPP_

#include "event/event.hpp"
#include "midi/iserializable.hpp"

namespace midi
{

    class TrackEvent final : public ISerializable
    {
    public:
        TrackEvent() = delete;
        TrackEvent(uint32_t deltaTime, std::unique_ptr<Event> event)
            : m_deltaTime(deltaTime), m_event(std::move(event)) {}

        virtual void Serialize(std::vector<uint8_t>& output) const override;

        virtual std::ostream& Print(std::ostream& out) const override
        {
            out << "Track Event: {delta time: " << m_deltaTime << ", ";
            if (m_event)
            {
                out << *m_event;
            }
            else
            {
                out << "nullptr";
            }

            out << "}";
            return out;
        }

    private:
        // a variable length quantity, (1 to 4 bytes) denoting the time since the previous event.
        // FIXME: If I want to edit the MIDI, I think I will need to store the absolute time instead
        uint32_t m_deltaTime;
        // 2 or more bytes describing the event, of which there are three main types : MIDI, SysEx and Meta.
        std::unique_ptr<Event> m_event;
    };

    /*
     * Track chunks (identifier = MTrk) contain a sequence of time-ordered events (MIDI and/or sequencer-specific data),
     * each of which has a delta time value associated with it - i.e. the amount of time (specified in tickdiv units)
     * since the previous event.
     */
    class TrackChunk final : public ISerializable
    {
    public:
        void PushEvent(uint32_t deltaTime, std::unique_ptr<Event> event);

        virtual void Serialize(std::vector<uint8_t>& output) const override;

        virtual std::ostream& Print(std::ostream& out) const override
        {
            out << "Track Chunk: {";
            for (auto it = m_events.begin(); it != m_events.end(); it++)
            {
                if (it != m_events.begin())
                {
                    out << ", ";
                }
                out << *it;
            }
            out << "}";

            return out;
        }

    private:
        std::vector<TrackEvent> m_events;
    };

} // namespace midi

#endif /* _TRACK_CHUNK_HPP_ */

