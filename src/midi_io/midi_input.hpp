#ifndef _MIDI_INPUT_H_
#define _MIDI_INPUT_H_

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "midi/chunk/event/event.hpp"

namespace midi_io
{

    struct TimedEvent
    {
        int64_t timing;
        midi::Event event;

        friend std::ostream& operator<<(std::ostream& out, const TimedEvent& event);
    };

    struct DeviceEvent
    {
        enum class Type { Added, Removed };

        Type type;
        std::string portName;
    };

    using MidiEventCallback = std::function<void(const TimedEvent&)>;
    using DeviceEventCallback = std::function<void(const DeviceEvent&)>;

    std::vector<std::string> ListPorts();

    /*
     * Class that will wrap a library that can receive MIDI inputs from either cable or Bluetooth
     * The MidiEventCallback is the function that will be executed when a MIDI input is received.
     * The DeviceEventCallback is the function that will be executed when a MIDI port is opened or closed.
     */
    class MidiInput
    {
    public:
        explicit MidiInput(MidiEventCallback onMidiEvent, DeviceEventCallback onDeviceEvent);
        ~MidiInput();

        bool Open(std::string portName);
        void Close();

        const std::optional<std::string>& GetCurrentPort() const;

    private:
        // Pimpl pattern just in case I wanna change the backend one day
        struct Impl;
        std::unique_ptr<Impl> m_impl;
    };

} // namespace midi_io

#endif /* _MIDI_INPUT_H_ */
