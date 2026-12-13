#ifndef _EVENT_HPP_
#define _EVENT_HPP_

#include <variant>

#include "meta_event.hpp"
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

    using MetaEvent = std::variant<SequenceNumberEvent,
                                   TextEvent,
                                   CopyrightEvent,
                                   TrackNameEvent,
                                   InstrumentNameEvent,
                                   LyricEvent,
                                   MarkerEvent,
                                   CuePointEvent,
                                   ProgramNameEvent,
                                   DeviceNameEvent,
                                   ChannelPrefixEvent,
                                   MidiPortEvent,
                                   EndOfTrackEvent,
                                   SetTempoEvent,
                                   SmpteOffsetEvent,
                                   TimeSignatureEvent,
                                   KeySignatureEvent,
                                   SequencerSpecificEvent,
                                   UnknownMetaEvent>;

    using Event = std::variant<MidiEvent, SysExEvent, MetaEvent>;

} // namespace midi

#endif /* _EVENT_HPP_ */
