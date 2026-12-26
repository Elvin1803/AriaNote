#ifndef _MIDI_INPUT_H_
#define _MIDI_INPUT_H_

#include <memory>
#include <string>

namespace midi_io
{

    std::vector<std::string> ListPorts();

    class MidiInput
    {
    public:
        MidiInput();
        ~MidiInput();
        bool Open(std::size_t portIndex);

    private:
        // Pimpl pattern just in case I wanna change the backend one day
        struct Impl;
        std::unique_ptr<Impl> m_impl;
    };

} // namespace midi_io

#endif /* _MIDI_INPUT_H_ */
