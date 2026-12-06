#ifndef _EVENT_HPP_
#define _EVENT_HPP_

#include "midi_event.hpp"
#include "sysex_event.hpp"

namespace midi
{

    using MidiEvent = std::variant<NoteOffEvent,
                                   NoteOnEvent,
                                   PolyphonicPressureEvent,
                                   ControllerChangeEvent,
                                   ProgramChangeEvent,
                                   ChannelPressureEvent,
                                   PitchBendEvent>;

    using Event = std::variant<MidiEvent, SysExEvent>;

} // namespace midi

#endif /* _EVENT_HPP_ */
