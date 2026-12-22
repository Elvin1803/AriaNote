#ifndef _SYSEX_EVENT_HPP_
#define _SYSEX_EVENT_HPP_

#include <cstdint>
#include <ostream>
#include <string>

namespace midi
{

    // -----------------------------------
    // We probably don't care about that ?
    // -----------------------------------
    struct SysExEvent
    {
        uint8_t status;
        std::string message;

        friend std::ostream& operator<<(std::ostream& out, const SysExEvent& e);
    };

    void Serialize(const SysExEvent& e, std::vector<uint8_t>& output);

} // namespace midi

#endif /* _SYSEX_EVENT_HPP_ */
