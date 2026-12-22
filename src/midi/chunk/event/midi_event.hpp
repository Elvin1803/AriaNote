#ifndef _MIDI_EVENT_HPP_
#define _MIDI_EVENT_HPP_

#include <cstdint>
#include <ostream>
#include <vector>

namespace midi
{

    // ----------------------------------------------------
    // Stop sounding the specified note, on MIDI channel n.
    // ----------------------------------------------------
    struct NoteOffEvent
    {
        uint8_t channel;
        uint8_t note;
        uint8_t velocity;

        friend std::ostream& operator<<(std::ostream& out, const NoteOffEvent& e);
    };

    // -----------------------------------------------------
    // Start sounding the specified note, on MIDI channel n.
    // -----------------------------------------------------
    struct NoteOnEvent
    {
        uint8_t channel;
        uint8_t note;
        uint8_t velocity = 64;

        friend std::ostream& operator<<(std::ostream& out, const NoteOnEvent& e);
    };

    // -------------------------------------------------------------------
    // Apply aftertouch pressure to the specified note, on MIDI channel n.
    // -------------------------------------------------------------------
    struct PolyphonicPressureEvent
    {
        uint8_t channel;
        uint8_t note;
        uint8_t pressure;

        friend std::ostream& operator<<(std::ostream& out, const PolyphonicPressureEvent& e);
    };

    // ----------------------------------------------------------
    // Set the specified controller, on MIDI channel n, to value.
    // ----------------------------------------------------------
    struct ControllerChangeEvent
    {
        uint8_t channel;
        uint8_t controller;
        uint8_t value;

        friend std::ostream& operator<<(std::ostream& out, const ControllerChangeEvent& e);
    };

    // ----------------------------------------------------------------------------
    // Select the specified program (i.e. voice, or instrument), on MIDI channel n.
    // ----------------------------------------------------------------------------
    struct ProgramChangeEvent
    {
        uint8_t channel;
        uint8_t program;

        friend std::ostream& operator<<(std::ostream& out, const ProgramChangeEvent& e);
    };

    // ----------------------------------------------------------------------------
    // Apply aftertouch pressure to all notes currently sounding on MIDI channel n.
    // ----------------------------------------------------------------------------
    struct ChannelPressureEvent
    {
        uint8_t channel;
        uint8_t pressure;

        friend std::ostream& operator<<(std::ostream& out, const ChannelPressureEvent& e);
    };

    // -------------------------------------------------------------------
    // Apply pitch bend to all notes currently sounding on MIDI channel n.
    // -------------------------------------------------------------------
    struct PitchBendEvent
    {
        uint8_t channel;
        // lsb (0 - 127) and msb (0 - 127) together form a 14-bit number, allowing fine adjustment to pitch.
        //
        // Using hex:
        // 00 40 is the central (no bend) setting.
        // 00 00 gives the maximum downwards bend,
        // 7F 7F the maximum upwards bend.
        uint16_t value;

        friend std::ostream& operator<<(std::ostream& out, const PitchBendEvent& e);
    };

    // 3 bytes : 8n note velocity
    void Serialize(const NoteOffEvent& e, std::vector<uint8_t>& output);
    // 3 bytes : 9n note velocity
    void Serialize(const NoteOnEvent& e, std::vector<uint8_t>& output);
    // 3 bytes : An note pressure
    void Serialize(const PolyphonicPressureEvent& e, std::vector<uint8_t>& output);
    // 3 bytes : Bn controller value
    void Serialize(const ControllerChangeEvent& e, std::vector<uint8_t>& output);
    // 2 bytes : Cn program
    void Serialize(const ProgramChangeEvent& e, std::vector<uint8_t>& output);
    // 2 bytes : Dn pressure
    void Serialize(const ChannelPressureEvent& e, std::vector<uint8_t>& output);
    // 3 bytes : En lsb msb
    void Serialize(const PitchBendEvent& e, std::vector<uint8_t>& output);

} // namespace midi

#endif /* _MIDI_EVENT_HPP_ */
