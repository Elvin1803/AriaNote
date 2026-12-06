#include "sysex_event.hpp"

namespace midi
{

    void Serialize(const SysExEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("SysExEvent::Serialize not implemented");
    }

    std::ostream& operator<<(std::ostream& out, const SysExEvent& e)
    {
        out << "SysExEvent: {message: " << e.message << "}";
        return out;
    }

} // namespace midi
