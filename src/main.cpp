#include "midi/midi_representation.hpp"
#include "midi_io/midi_input.hpp"
#include "utils/logger.hpp"

// FIXME: better handling of the args
int main(int argc, char** argv)
{
    /*
    if (argc < 2)
    {
        LOG_ERROR("Usage: ./AriaNote <midi file>");
        return 1;
    }

    LOG_TRACE("Started AriaNote");

    try
    {
        midi::MidiRepresentation r(argv[1]);
    }
    catch (const std::exception& e)
    {
        LOG_ERROR("Could not parse MIDI input\nReason: {}", e.what());
    }
    */

    const auto ports = midi_io::ListPorts();
    for (std::size_t i = 0; i < ports.size(); ++i)
    {
        LOG_INFO("Port {} : {}", i, ports[i]);
    }

    midi_io::MidiInput midiInput;
    while (!midiInput.Open(0)) {}

    LOG_TRACE("Opened midi port");

    while(true) {}

    return 0;
}
