#ifndef _SYSEX_EVENT_HPP_
#define _SYSEX_EVENT_HPP_

namespace midi
{

    // FIXME: I don't understand continuation events nor escape sequences
    struct SysExEvent
    {
        SysExEvent();

        std::string message;
    };

    void Serialize(const SysExEvent& e, std::vector<uint8_t>& output);

    std::ostream& operator<<(std::ostream& out, const SysExEvent& e);


} // namespace midi

#endif /* _SYSEX_EVENT_HPP_ */
