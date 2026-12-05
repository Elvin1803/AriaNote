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

    enum class EventType : uint8_t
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
        PitchBend       = 0xE0,

        // ------------------------------
        // SysEx events
        // ------------------------------
        // <sysex event> is used to specify a MIDI system exclusive message, either as one unit or in packets, or as an
        // "escape" to specify any arbitrary bytes to be transmitted.
        SysEx           = 0xF0,
        // Another form of sysex event is provided which does not imply that an F0 should be transmitted. This may be
        // used as an "escape" to provide for the transmission of things which would not otherwise be legal, including
        // system realtime messages, song pointer or select, MIDI Time Code, etc.
        SysExEscape     = 0xF7,

        // ------------------------------
        // Meta events
        // ------------------------------
        // <meta-event> specifies non-MIDI information useful to this format or to sequencers.
        Meta            = 0xFF
    };

} // namespace midi

#endif /* _MIDI_FORMAT_HPP_ */
