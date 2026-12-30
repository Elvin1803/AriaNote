#include "app.hpp"

namespace AriaNote
{

    App::App()
        : m_midiInput([this](const midi_io::TimedEvent& e) { m_midiEventQueue.Push(e); },
                      [this](const midi_io::DeviceEvent& e) { m_deviceEventQueue.Push(e); })
    {}

    void App::Run()
    {
        while (true)
        {
            ProcessDeviceEvents();
            ProcessMidiEvents();
        }
    };

    void App::ProcessDeviceEvents()
    {
        using Type = midi_io::DeviceEvent::Type;

        const auto& currentPort = m_midiInput.GetCurrentPort();
        for (const auto& e : m_deviceEventQueue.Drain())
        {
            if (e.type == Type::Added && !m_midiInput.GetCurrentPort())
            {
                if (m_midiInput.Open(e.portName))
                {
                    LOG_TRACE("Opened Midi Port {}", e.portName);
                }
                else
                {
                    LOG_ERROR("Could not open Midi Port {}", e.portName);
                }
            }
            else if (e.type == Type::Removed && currentPort && currentPort == e.portName)
            {
                m_midiInput.Close();
                LOG_TRACE("Closed Midi Port {}", e.portName);
            }
        }
    }

    void App::ProcessMidiEvents()
    {
        for (const auto& e : m_midiEventQueue.Drain())
        {
            LOG_TRACE(e);
        }
    }

};
