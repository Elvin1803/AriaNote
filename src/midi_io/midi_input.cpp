#include "midi_input.hpp"

#include "midi/midi_parser.hpp"
#include "midi/midi_utils.hpp"

namespace midi_io
{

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
        libremidi::midi_in input{
            libremidi::input_configuration
            {
                .on_message = [this](const libremidi::message& m) {
                    auto timestamp = m.timestamp;
                    const std::vector<uint8_t> bytes(m.bytes.begin(), m.bytes.end());
                    midi::ByteReader reader(bytes);
                    if (auto event = midi::parser::ParseLiveEvent(reader))
                    {
                        LOG_DEBUG("Received live message: timestamp: {}, event: ", timestamp);
                        LOG_TRACE(*event);
                    }
                }
            }
        };
    };

    MidiInput::MidiInput()
        : m_impl(std::make_unique<Impl>()) {}

    MidiInput::~MidiInput() = default;

    bool MidiInput::Open(std::size_t portIndex)
    {
        libremidi::observer observer;
        const auto ports = observer.get_input_ports();
        if (portIndex >= ports.size())
        {
            return false;
        }

        m_impl->input.open_port(ports[portIndex]);
        return m_impl->input.is_port_open();
    }

};
