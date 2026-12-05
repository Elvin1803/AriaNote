/*
 * sources:
 * - http://www.somascape.org/midi/tech/mfile.html
 * - https://midimusic.github.io/tech/midispec.html
 */

#ifndef _MIDI_FORMAT_HPP_
#define _MIDI_FORMAT_HPP_

namespace midi
{

    inline constexpr std::string_view s_headerIdentifier = "MThd";
    inline constexpr std::string_view s_trackIdentifier  = "MTrk";

    enum class MidiEventType : uint8_t
    {
        // ------------------------------
        // Midi events
        // ------------------------------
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

} // namespace midi

#endif /* _MIDI_FORMAT_HPP_ */
