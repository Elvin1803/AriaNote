#include "midi/midi_representation.hpp"
#include "utils/logger.hpp"

// FIXME: better handling of the args
int main(int argc, char** argv)
{
    if (argc < 2)
    {
        LOG_ERROR("Usage: ./AriaNote <midi file>");
        return 1;
    }

    LOG_TRACE("Started AriaNote");

    midi::MidiRepresentation r(argv[1]);

    return 0;
}
