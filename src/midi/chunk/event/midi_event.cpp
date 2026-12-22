#include "midi_event.hpp"

#include "midi/midi_format.hpp"

namespace midi {

    namespace
    {
        // Status byte = event type (4 MSB) | midi channel (4 LSB)
        uint8_t Status(MidiEventType type, uint8_t channel)
        {
            return static_cast<uint8_t>(static_cast<uint8_t>(type) | (channel & 0x0F));
        }

        // Data bytes always have their MSB cleared (0-127), we will assume the data is correctly formatted.
        // If not, well too bad ig...
        uint8_t Data(uint8_t value)
        {
            return value & 0x7F;
        }
    } // namespace

    void Serialize(const NoteOffEvent& e, std::vector<uint8_t>& output)
    {
        output.push_back(Status(MidiEventType::NoteOff, e.channel));
        output.push_back(Data(e.note));
        output.push_back(Data(e.velocity));
    }

    void Serialize(const NoteOnEvent& e, std::vector<uint8_t>& output)
    {
        output.push_back(Status(MidiEventType::NoteOn, e.channel));
        output.push_back(Data(e.note));
        output.push_back(Data(e.velocity));
    }

    void Serialize(const PolyphonicPressureEvent& e, std::vector<uint8_t>& output)
    {
        output.push_back(Status(MidiEventType::PolyPressure, e.channel));
        output.push_back(Data(e.note));
        output.push_back(Data(e.pressure));
    }

    void Serialize(const ControllerChangeEvent& e, std::vector<uint8_t>& output)
    {
        output.push_back(Status(MidiEventType::ControlChange, e.channel));
        output.push_back(Data(e.controller));
        output.push_back(Data(e.value));
    }

    void Serialize(const ProgramChangeEvent& e, std::vector<uint8_t>& output)
    {
        output.push_back(Status(MidiEventType::ProgramChange, e.channel));
        output.push_back(Data(e.program));
    }

    void Serialize(const ChannelPressureEvent& e, std::vector<uint8_t>& output)
    {
        output.push_back(Status(MidiEventType::ChannelPressure, e.channel));
        output.push_back(Data(e.pressure));
    }

    void Serialize(const PitchBendEvent& e, std::vector<uint8_t>& output)
    {
        output.push_back(Status(MidiEventType::PitchBend, e.channel));
        output.push_back(static_cast<uint8_t>(e.value & 0x7F));
        output.push_back(static_cast<uint8_t>((e.value >> 7) & 0x7F));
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
