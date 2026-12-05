#ifndef _SYSEX_EVENT_HPP_
#define _SYSEX_EVENT_HPP_

#include "event.hpp"

namespace midi
{

    // FIXME: I don't understand continuation events nor escape sequences
    class SysExEvent final : public Event
    {
    public:
        SysExEvent();

        virtual void Serialize(std::vector<uint8_t>& output) const override;

    private:
        std::string m_message;
    };

} // namespace midi

#endif /* _SYSEX_EVENT_HPP_ */
