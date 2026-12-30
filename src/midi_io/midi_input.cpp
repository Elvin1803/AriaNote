#include "midi_input.hpp"

#include "midi/midi_parser.hpp"
#include "midi/midi_utils.hpp"

namespace midi_io
{

    std::ostream& operator<<(std::ostream& out, const TimedEvent& event)
    {
        out << "TimedEvent: {timing: " << event.timing
            << ", Event: " << event.event << "}";

        return out;
    }

    std::vector<std::string> ListPorts()
    {
        libremidi::observer observer;

        std::vector<std::string> names;
        for (const auto& port : observer.get_input_ports())
        {
            names.push_back(port.display_name);
        }
        return names;
    }

    struct MidiInput::Impl
    {
        MidiEventCallback onMidiEvent;
        DeviceEventCallback onDeviceEvent;
        libremidi::midi_in input;
        libremidi::observer observer;
        std::optional<std::string> currentPort;

        Impl(MidiEventCallback onMidiEvent, DeviceEventCallback onDeviceEvent)
            : onMidiEvent(std::move(onMidiEvent)),
              onDeviceEvent(std::move(onDeviceEvent)),
              input{libremidi::input_configuration{
                    .on_message = [this](const libremidi::message& m) {
                        auto timestamp = m.timestamp;
                        const std::vector<uint8_t> bytes(m.bytes.begin(), m.bytes.end());
                        midi::ByteReader reader(bytes);
                        if (auto event = midi::parser::ParseLiveEvent(reader))
                        {
                            this->onMidiEvent({timestamp, event.value()});
                        }
                    }
                }},
              observer{libremidi::observer_configuration{
                  .input_added = [this](const libremidi::input_port& p) {
                      this->onDeviceEvent({DeviceEvent::Type::Added, {p.display_name}});
                  },
                  .input_removed = [this](const libremidi::input_port& p) {
                      this->onDeviceEvent({DeviceEvent::Type::Removed, {p.display_name}});
                  }
                }}
        {}
    };

    MidiInput::MidiInput(MidiEventCallback onMidiEvent, DeviceEventCallback onDeviceEvent)
        : m_impl(std::make_unique<Impl>(onMidiEvent, onDeviceEvent)) {}

    MidiInput::~MidiInput() = default;

    bool MidiInput::Open(std::string portName)
    {
        for (const auto& candidate : m_impl->observer.get_input_ports())
        {
            if (candidate.display_name == portName)
            {
                m_impl->input.open_port(candidate);
                if (!m_impl->input.is_port_open())
                {
                    return false;
                }
                m_impl->currentPort = portName;
                return true;
            }
        }
        return false;
    }

    void MidiInput::Close()
    {
        m_impl->input.close_port();
        m_impl->currentPort.reset();
    }

    const std::optional<std::string>& MidiInput::GetCurrentPort() const
    {
        return m_impl->currentPort;
    }

};
