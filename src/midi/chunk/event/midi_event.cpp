#include "midi_event.hpp"

namespace midi {

    void Serialize(const NoteOffEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("NoteOffEvent::Serialize not implemented");
    }

    void Serialize(const NoteOnEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("NoteOnEvent::Serialize not implemented");
    }

    void Serialize(const PolyphonicPressureEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("PolyphonicPressureEvent::Serialize not implemented");
    }

    void Serialize(const ControllerChangeEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("ControllerChangeEvent::Serialize not implemented");
    }

    void Serialize(const ProgramChangeEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("ProgramChangeEvent::Serialize not implemented");
    }


    void Serialize(const ChannelPressureEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("ChannelPressureEvent::Serialize not implemented");
    }

    void Serialize(const PitchBendEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("PitchBendEvent::Serialize not implemented");
    }


    std::ostream& operator<<(std::ostream& out, const NoteOffEvent& e)
    {
        out << "Note Off: {channel: " << static_cast<int>(e.channel)
            << ", note: " << static_cast<int>(e.note)
            << ", velocity:" << static_cast<int>(e.velocity) << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const NoteOnEvent& e)
    {
        out << "Note On: {channel: " << static_cast<int>(e.channel)
            << ", note: " << static_cast<int>(e.note)
            << ", velocity:" << static_cast<int>(e.velocity) << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const PolyphonicPressureEvent& e)
    {
        out << "Polyphonic Pressure: {channel: " << static_cast<int>(e.channel)
            << ", note: " << static_cast<int>(e.note)
            << ", pressure:" << static_cast<int>(e.pressure) << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const ControllerChangeEvent& e)
    {
        out << "Controller Change: {channel: " << static_cast<int>(e.channel)
            << ", controller: " << static_cast<int>(e.controller)
            << ", value:" << static_cast<int>(e.value) << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const ProgramChangeEvent& e)
    {
        out << "Program Change: {channel: " << static_cast<int>(e.channel)
            << ", program:" << static_cast<int>(e.program) << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const ChannelPressureEvent& e)
    {
        out << "Channel Pressure: {channel: " << static_cast<int>(e.channel)
            << ", pressure:" << static_cast<int>(e.pressure) << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const PitchBendEvent& e)
    {
        out << "Pitch Bend: {channel: " << static_cast<int>(e.channel)
            << ", value:" << e.value << "}";
        return out;
    }

} // namespace midi
