#ifndef _APP_H_
#define _APP_H_

#include "midi_io/midi_input.hpp"
#include "utils/thread_safe_queue.hpp"

namespace AriaNote
{

    class App
    {
    public:
        App();

        void Run();

    private:
        void ProcessDeviceEvents();
        void ProcessMidiEvents();

    private:
        utils::ThreadSafeQueue<midi_io::TimedEvent> m_midiEventQueue;
        utils::ThreadSafeQueue<midi_io::DeviceEvent> m_deviceEventQueue;

        midi_io::MidiInput m_midiInput;
    };

} // namespace AriaNote

#endif /* _APP_H_ */
