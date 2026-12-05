#ifndef _MIDI_EVENT_HPP_
#define _MIDI_EVENT_HPP_

#include "event.hpp"

namespace midi
{

    class MidiEvent : public Event
    {
    public:
    MidiEvent(uint8_t channel) :
        m_channel(channel) {}

    protected:
        uint8_t m_channel;
    };

    // ----------------------------------------------------
    // Stop sounding the specified note, on MIDI channel n.
    // ----------------------------------------------------
    class NoteOffEvent final : public MidiEvent
    {
    public:
        NoteOffEvent(uint8_t channel, uint8_t note, uint8_t velocity) :
            MidiEvent(channel), m_note(note), m_velocity(velocity) {}

        // 3 bytes : 8n note velocity
        virtual void Serialize(std::vector<uint8_t>& output) const override;

        virtual std::ostream& Print(std::ostream& out) const override
        {
            out << "Note Off: {channel" << static_cast<int>(m_channel)
                << ", note: " << static_cast<int>(m_note)
                << ", velocity:" << static_cast<int>(m_velocity) << "}";
            return out;
        }

    private:
        uint8_t m_note;
        uint8_t m_velocity = 64;
    };

    // -----------------------------------------------------
    // Start sounding the specified note, on MIDI channel n.
    // -----------------------------------------------------
    class NoteOnEvent final : public MidiEvent
    {
    public:
        NoteOnEvent(uint8_t channel, uint8_t note, uint8_t velocity) :
            MidiEvent(channel), m_note(note), m_velocity(velocity) {}

        // 3 bytes : 9n note velocity
        virtual void Serialize(std::vector<uint8_t>& output) const override;

        virtual std::ostream& Print(std::ostream& out) const override
        {
            out << "Note On: {channel" << static_cast<int>(m_channel)
                << ", note: " << static_cast<int>(m_note)
                << ", velocity:" << static_cast<int>(m_velocity) << "}";
            return out;
        }

    private:
        uint8_t m_note;
        uint8_t m_velocity = 64;
    };

    // -------------------------------------------------------------------
    // Apply aftertouch pressure to the specified note, on MIDI channel n.
    // -------------------------------------------------------------------
    class PolyphonicPressureEvent final : public MidiEvent
    {
    public:
        PolyphonicPressureEvent(uint8_t channel, uint8_t note, uint8_t pressure) :
            MidiEvent(channel), m_note(note), m_pressure(pressure) {}

        // 3 bytes : An note pressure
        virtual void Serialize(std::vector<uint8_t>& output) const override;

        virtual std::ostream& Print(std::ostream& out) const override
        {
            out << "Polyphonic Pressure: {channel" << static_cast<int>(m_channel)
                << ", note: " << static_cast<int>(m_note)
                << ", pressure:" << static_cast<int>(m_pressure) << "}";
            return out;
        }

    private:
        uint8_t m_note;
        uint8_t m_pressure;
    };

    // -------------------------------------------------------------------
    // Apply aftertouch pressure to the specified note, on MIDI channel n.
    // -------------------------------------------------------------------
    class ControllerChangeEvent final : public MidiEvent
    {
    public:
        ControllerChangeEvent(uint8_t channel, uint8_t controller, uint8_t value) :
            MidiEvent(channel), m_controller(controller), m_value(value) {}

        // 3 bytes : Bn controller value
        virtual void Serialize(std::vector<uint8_t>& output) const override;

        virtual std::ostream& Print(std::ostream& out) const override
        {
            out << "Controller Change: {channel" << static_cast<int>(m_channel)
                << ", controller: " << static_cast<int>(m_controller)
                << ", value:" << static_cast<int>(m_value) << "}";
            return out;
        }

    private:
        uint8_t m_controller;
        uint8_t m_value;
    };

    // ----------------------------------------------------------------------------
    // Select the specified program (i.e. voice, or instrument), on MIDI channel n.
    // ----------------------------------------------------------------------------
    class ProgramChangeEvent final : public MidiEvent
    {
    public:
        ProgramChangeEvent(uint8_t channel, uint8_t program) :
            MidiEvent(channel), m_program(program) {}

        // 2 bytes : Cn program
        virtual void Serialize(std::vector<uint8_t>& output) const override;

        virtual std::ostream& Print(std::ostream& out) const override
        {
            out << "Program Change: {channel" << static_cast<int>(m_channel)
                << ", program: " << static_cast<int>(m_program) << "}";
            return out;
        }

    private:
        uint8_t m_program;
    };

    // ----------------------------------------------------------------------------
    // Select the specified program (i.e. voice, or instrument), on MIDI channel n.
    // ----------------------------------------------------------------------------
    class ChannelPressureEvent final : public MidiEvent
    {
    public:
        ChannelPressureEvent(uint8_t channel, uint8_t pressure) :
            MidiEvent(channel), m_pressure(pressure) {}

        // 2 bytes : Dn pressure
        virtual void Serialize(std::vector<uint8_t>& output) const override;

        virtual std::ostream& Print(std::ostream& out) const override
        {
            out << "Channel Pressure: {channel" << static_cast<int>(m_channel)
                << ", pressure: " << static_cast<int>(m_pressure) << "}";
            return out;
        }

    private:
        uint8_t m_pressure;
    };

    // -------------------------------------------------------------------
    // Apply pitch bend to all notes currently sounding on MIDI channel n.
    // -------------------------------------------------------------------
    class PitchBendEvent final : public MidiEvent
    {
    public:
    PitchBendEvent(uint8_t channel, uint8_t lsb, uint8_t msb) :
            MidiEvent(channel), m_lsb(lsb), m_msb(msb) {}

        // 3 bytes : En lsb msb
        virtual void Serialize(std::vector<uint8_t>& output) const override;

        virtual std::ostream& Print(std::ostream& out) const override
        {
            out << "Pitch Bend: {channel" << static_cast<int>(m_channel)
                << ", lsb: " << static_cast<int>(m_lsb)
                << ", msb: " << static_cast<int>(m_msb) << "}";
            return out;
        }

    private:
        // lsb (0 - 127) and msb (0 - 127) together form a 14-bit number, allowing fine adjustment to pitch.
        //
        // Using hex:
        // 00 40 is the central (no bend) setting.
        // 00 00 gives the maximum downwards bend,
        // 7F 7F the maximum upwards bend.
        uint8_t m_lsb;
        uint8_t m_msb;
    };


} // namespace midi

#endif /* _MIDI_EVENT_HPP_ */
