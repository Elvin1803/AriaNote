#ifndef _META_EVENT_H_
#define _META_EVENT_H_

#include <cstdint>
#include <ostream>
#include <string>
#include <vector>

#include "midi/midi_format.hpp"

namespace midi
{

    // -------------------------------------------------------------------------------------------------
    // number is a 16-bit value specifying the sequence number (as would be used in a MIDI Cue message).
    // -------------------------------------------------------------------------------------------------
    struct SequenceNumberEvent
    {
        uint16_t number;

        friend std::ostream& operator<<(std::ostream& out, const SequenceNumberEvent& e);
    };

    // ----------------------------------
    //  text is any amount of ASCII text.
    // ----------------------------------
    struct TextEvent
    {
        std::string text;

        friend std::ostream& operator<<(std::ostream& out, const TextEvent& e);
    };

    // --------------------------------------------------------------------------------------------
    // copyright is comprising the characters '(C)' along with the year and owner of the copyright.
    // --------------------------------------------------------------------------------------------
    struct CopyrightEvent
    {
        std::string copyright;

        friend std::ostream& operator<<(std::ostream& out, const CopyrightEvent& e);
    };

    // --------------------------------------------------------------------------------------------------------------
    // It's interpretation depends on its context. If it occurs in the first track of a format 0 or 1 MIDI file, then
    // it gives the Sequence Name. Otherwise it gives the Track Name.
    // --------------------------------------------------------------------------------------------------------------
    struct TrackNameEvent
    {
        std::string trackName;

        friend std::ostream& operator<<(std::ostream& out, const TrackNameEvent& e);
    };

    // ----------------------------------------------------------------------------------------------
    // textual clue regarding the intended instrumentation for a track (e.g. 'Piano' or 'Flute', etc)
    // ----------------------------------------------------------------------------------------------
    struct InstrumentNameEvent
    {
        std::string instrumentName;

        friend std::ostream& operator<<(std::ostream& out, const InstrumentNameEvent& e);
    };

    // -----------------------------------------------
    // contains a song's lyric (the words to be sung).
    // -----------------------------------------------
    struct LyricEvent
    {
        std::string lyric;

        friend std::ostream& operator<<(std::ostream& out, const LyricEvent& e);
    };

    // ---------------------------------------------------------------------------------------------
    // used to label points within a sequence, e.g. rehearsal letters, loop points, or section names
    // ---------------------------------------------------------------------------------------------
    struct MarkerEvent
    {
        std::string marker;

        friend std::ostream& operator<<(std::ostream& out, const MarkerEvent& e);
    };

    // -------------------------------------------------------------------------------------------------------------
    // used to describe something that happens within a film, video or stage production at that point in the musical
    // score.
    // -------------------------------------------------------------------------------------------------------------
    struct CuePointEvent
    {
        std::string cuePoint;

        friend std::ostream& operator<<(std::ostream& out, const CuePointEvent& e);
    };

    // ------------------------------------------------------------------------------------------------------------
    // used to embed the patch/program name that is called up by the immediately subsequent Bank Select and Program
    // Change messages.
    // ------------------------------------------------------------------------------------------------------------
    struct ProgramNameEvent
    {
        std::string programName;

        friend std::ostream& operator<<(std::ostream& out, const ProgramNameEvent& e);
    };

    // ---------------------------------------------------------------------------
    // used to identify the hardware device used to produce sounds for this track.
    // ---------------------------------------------------------------------------
    struct DeviceNameEvent
    {
        std::string deviceName;

        friend std::ostream& operator<<(std::ostream& out, const DeviceNameEvent& e);
    };

    // -----------------------------------------------------
    // channel is a byte specifying the MIDI channel (0-15).
    // -----------------------------------------------------
    struct ChannelPrefixEvent
    {
        uint8_t channel;

        friend std::ostream& operator<<(std::ostream& out, const ChannelPrefixEvent& e);
    };

    // ------------------------------------------------
    // port is a byte specifying the MIDI port (0-127).
    // ------------------------------------------------
    struct MidiPortEvent
    {
        uint8_t port;

        friend std::ostream& operator<<(std::ostream& out, const MidiPortEvent& e);
    };

    // -----------------------------------------------------------------------------------------------------------------
    // This mandatory event must be the last event in each MTrk chunk, and that should be the only occurrence per track.
    // -----------------------------------------------------------------------------------------------------------------
    struct EndOfTrackEvent
    {
        friend std::ostream& operator<<(std::ostream& out, const EndOfTrackEvent& e);
    };

    // --------------------------------------------------------------------------------------------
    // contains a 24-bit value specifying the tempo as the number of microseconds per quarter note.
    // --------------------------------------------------------------------------------------------
    struct SetTempoEvent
    {
        uint32_t microsecondsPerQuarterNote;

        friend std::ostream& operator<<(std::ostream& out, const SetTempoEvent& e);
    };

    // --------------------------------------------------------------
    // used to specify the SMPTE time at which the track is to start.
    // --------------------------------------------------------------
    struct SmpteOffsetEvent
    {
        uint8_t hours;
        uint8_t minutes;
        uint8_t seconds;
        uint8_t frames;
        uint8_t subframes;

        friend std::ostream& operator<<(std::ostream& out, const SmpteOffsetEvent& e);
    };

    // --------------------------------------------------------------
    // * nn is a byte specifying the numerator of the time signature (as notated).
    // * dd is a byte specifying the denominator of the time signature as a negative power of 2
    // * cc is a byte specifying the number of MIDI clocks between metronome clicks.
    // * bb is a byte specifying the number of notated 32nd-notes in a MIDI quarter-note (24 MIDI Clocks). The usual
    //   value for this parameter is 8, though some sequencers allow the user to specify that what MIDI thinks of as a
    //   quarter note, should be notated as something else.
    // --------------------------------------------------------------
    struct TimeSignatureEvent
    {
        uint8_t numerator;
        uint8_t denominatorPower;
        uint8_t clocksPerClick;
        uint8_t thirtySecondsPer24Clocks;

        friend std::ostream& operator<<(std::ostream& out, const TimeSignatureEvent& e);
    };

    // -------------------------------------------------------------------------------------------------
    // * sf is a byte specifying the number of flats (-ve) or sharps (+ve) that identifies the key signature
    //   (-7 = 7 flats, -1 = 1 flat, 0 = key of C, 1 = 1 sharp, etc).
    // * mi is a byte specifying a major (0) or minor (1) key.
    // -------------------------------------------------------------------------------------------------
    struct KeySignatureEvent
    {
        int8_t sharpsOrFlats;
        bool minor;

        friend std::ostream& operator<<(std::ostream& out, const KeySignatureEvent& e);
    };

    // ----------------------------------------------------------
    // The first 1 or 3 bytes of data is a manufacturer's ID code
    // ----------------------------------------------------------
    struct SequencerSpecificEvent
    {
        std::vector<uint8_t> data;

        friend std::ostream& operator<<(std::ostream& out, const SequencerSpecificEvent& e);
    };

    // ----------------------------------------------------------------------------------------------------------------
    // Since this is not an exhaustive list of meta events, if we encounter one we do not know about, we will just keep
    // it as is, and ignore it. We only keep it for serialising it back.
    // ----------------------------------------------------------------------------------------------------------------
    struct UnknownMetaEvent
    {
        MetaEventType type;
        std::vector<uint8_t> data;

        friend std::ostream& operator<<(std::ostream& out, const UnknownMetaEvent& e);
    };

    // FF 00 02 ssss
    void Serialize(const SequenceNumberEvent& e, std::vector<uint8_t>& output);
    // FF 01 len text
    void Serialize(const TextEvent& e, std::vector<uint8_t>& output);
    // FF 02 len text
    void Serialize(const CopyrightEvent& e, std::vector<uint8_t>& output);
    // FF 03 len text
    void Serialize(const TrackNameEvent& e, std::vector<uint8_t>& output);
    // FF 04 len text
    void Serialize(const InstrumentNameEvent& e, std::vector<uint8_t>& output);
    // FF 05 len text
    void Serialize(const LyricEvent& e, std::vector<uint8_t>& output);
    // FF 06 len text
    void Serialize(const MarkerEvent& e, std::vector<uint8_t>& output);
    // FF 07 len text
    void Serialize(const CuePointEvent& e, std::vector<uint8_t>& output);
    // FF 08 len text
    void Serialize(const ProgramNameEvent& e, std::vector<uint8_t>& output);
    // FF 09 len text
    void Serialize(const DeviceNameEvent& e, std::vector<uint8_t>& output);
    // FF 20 01 cc
    void Serialize(const ChannelPrefixEvent& e, std::vector<uint8_t>& output);
    // FF 21 01 pp
    void Serialize(const MidiPortEvent& e, std::vector<uint8_t>& output);
    // FF 2F 00
    void Serialize(const EndOfTrackEvent& e, std::vector<uint8_t>& output);
    // FF 51 03 tttttt
    void Serialize(const SetTempoEvent& e, std::vector<uint8_t>& output);
    // FF 54 05 hr mn se fr ff
    void Serialize(const SmpteOffsetEvent& e, std::vector<uint8_t>& output);
    // FF 58 04 nn dd cc bb
    void Serialize(const TimeSignatureEvent& e, std::vector<uint8_t>& output);
    // FF 59 02 sf mi
    void Serialize(const KeySignatureEvent& e, std::vector<uint8_t>& output);
    // FF 7F len data
    void Serialize(const SequencerSpecificEvent& e, std::vector<uint8_t>& output);
    // FF type len data
    void Serialize(const UnknownMetaEvent& e, std::vector<uint8_t>& output);

} // namespace midi

#endif /* _META_EVENT_H_ */
