#include "midi_event.hpp"

namespace midi {

    void NoteOffEvent::Serialize(std::vector<uint8_t>& output) const
    {
        LOG_WARN("NoteOffEvent::Serialize not implemented");
    }

    void NoteOnEvent::Serialize(std::vector<uint8_t>& output) const
    {
        LOG_WARN("NoteOnEvent::Serialize not implemented");
    }

    void PolyphonicPressureEvent::Serialize(std::vector<uint8_t>& output) const
    {
        LOG_WARN("PolyphonicPressureEvent::Serialize not implemented");
    }

    void ControllerChangeEvent::Serialize(std::vector<uint8_t>& output) const
    {
        LOG_WARN("ControllerChangeEvent::Serialize not implemented");
    }

    void ProgramChangeEvent::Serialize(std::vector<uint8_t>& output) const
    {
        LOG_WARN("ProgramChangeEvent::Serialize not implemented");
    }

    void ChannelPressureEvent::Serialize(std::vector<uint8_t>& output) const
    {
        LOG_WARN("ChannelPressureEvent::Serialize not implemented");
    }

    void PitchBendEvent::Serialize(std::vector<uint8_t>& output) const
    {
        LOG_WARN("PitchBendEvent::Serialize not implemented");
    }

} // namespace midi
