/*
 * sources:
 * - http://www.somascape.org/midi/tech/mfile.html
 * - https://midimusic.github.io/tech/midispec.html
 */

#ifndef _MIDI_FORMAT_HPP_
#define _MIDI_FORMAT_HPP_

#include <cstdint>
#include <string_view>

namespace midi
{

    inline constexpr std::string_view s_headerIdentifier = "MThd";
    inline constexpr std::string_view s_trackIdentifier  = "MTrk";

    enum class MidiEventType : uint8_t
    {
        // This message is sent when a note is released (ended).
        NoteOff         = 0x80,
        // This message is sent when a note is depressed (start).
        NoteOn          = 0x90,
        // This message is sent when a controller value changes. Controllers include devices such as pedals and levers.
        // Certain controller numbers are reserved for specific purposes. See Channel Mode Messages.
        PolyPressure    = 0xA0,
        // This message is sent when a controller (pedals, levers etc.) value changes.
        ControlChange   = 0xB0,
        // This message sent when the patch number changes.
        ProgramChange   = 0xC0,
        // This message is most often sent by pressing down on the key after it "bottoms out". This message is different
        // from polyphonic after-touch. Use this message to send the single greatest pressure value (of all the current
        // depressed keys).
        ChannelPressure = 0xD0,
        // This message is sent to indicate a change in the pitch wheel. The pitch wheel is measured by a fourteen bit
        // value. Centre (no pitch change) is 2000H. Sensitivity is a function of the transmitter.
        PitchBend       = 0xE0
    };

    enum class MetaEventType : uint8_t
    {
        // This optional event, which must occur at the beginning of a track, before any nonzero delta-times, and before
        // any transmittable MIDI events, specifies the number of a sequence.
        SequenceNumber    = 0x00,
        // Any amount of text describing anything.
        Text              = 0x01,
        // Contains a copyright notice as printable ASCII text.
        Copyright         = 0x02,
        // If in a format 0 track, or the first track in a format 1 file, the name of the sequence.
        // Otherwise, the name of the track.
        TrackName         = 0x03,
        // A description of the type of instrumentation to be used in that track.
        InstrumentName    = 0x04,
        // A lyric to be sung.
        Lyric             = 0x05,
        // Normally in a format 0 track, or the first track in a format 1 file.
        Marker            = 0x06,
        // A description of something happening on a film or video screen or stage at that point in the musical score.
        CuePoint          = 0x07,
        // This optional event is used to embed the patch/program name that is called up by the immediately subsequent
        // Bank Select and Program Change messages
        ProgramName       = 0x08,
        // This optional event is used to identify the hardware device used to produce sounds for this track.
        DeviceName        = 0x09,
        // This optional event is used to associate any subsequent SysEx and Meta events with a particular MIDI channel,
        // and will remain in effect until the next MIDI Channel Prefix Meta event or the next MIDI event.
        ChannelPrefix     = 0x20,
        // This optional event specifies the MIDI output port on which data within this MTrk chunk will be transmitted.
        MidiPort          = 0x21,
        // This mandatory event must be the last event in each MTrk chunk, and that should be the only occurrence per
        // track.
        EndOfTrack        = 0x2F,
        // This event indicates a tempo change.
        SetTempo          = 0x51,
        // This event, if present, designates the SMPTE time at which the track chunk is supposed to start.
        SmpteOffset       = 0x54,
        // The time signature is expressed as four numbers. nn and dd represent the numerator and denominator of the
        // time signature as it would be notated.
        TimeSignature     = 0x58,
        // This event indicates a tempo change.
        KeySignature      = 0x59,
        // This optional event can be used to store sequencer-specific information.
        SequencerSpecific = 0x7F
    };

} // namespace midi

#endif /* _MIDI_FORMAT_HPP_ */
