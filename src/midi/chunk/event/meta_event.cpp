#include "meta_event.hpp"

namespace midi {

    void Serialize(const SequenceNumberEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("SequenceNumberEvent::Serialize not implemented");
    }

    void Serialize(const TextEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("TextEvent::Serialize not implemented");
    }

    void Serialize(const CopyrightEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("CopyrightEvent::Serialize not implemented");
    }

    void Serialize(const TrackNameEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("TrackNameEvent::Serialize not implemented");
    }

    void Serialize(const InstrumentNameEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("InstrumentNameEvent::Serialize not implemented");
    }

    void Serialize(const LyricEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("LyricEvent::Serialize not implemented");
    }

    void Serialize(const MarkerEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("MarkerEvent::Serialize not implemented");
    }

    void Serialize(const CuePointEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("CuePointEvent::Serialize not implemented");
    }

    void Serialize(const ProgramNameEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("ProgramNameEvent::Serialize not implemented");
    }

    void Serialize(const DeviceNameEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("DeviceNameEvent::Serialize not implemented");
    }

    void Serialize(const ChannelPrefixEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("ChannelPrefixEvent::Serialize not implemented");
    }

    void Serialize(const MidiPortEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("MidiPortEvent::Serialize not implemented");
    }

    void Serialize(const EndOfTrackEvent&, std::vector<uint8_t>& output)
    {
        LOG_WARN("EndOfTrackEvent::Serialize not implemented");
    }

    void Serialize(const SetTempoEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("SetTempoEvent::Serialize not implemented");
    }

    void Serialize(const SmpteOffsetEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("SmpteOffsetEvent::Serialize not implemented");
    }

    void Serialize(const TimeSignatureEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("TimeSignatureEvent::Serialize not implemented");
    }

    void Serialize(const KeySignatureEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("KeySignatureEvent::Serialize not implemented");
    }

    void Serialize(const SequencerSpecificEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("SequencerSpecificEvent::Serialize not implemented");
    }

    void Serialize(const UnknownMetaEvent& e, std::vector<uint8_t>& output)
    {
        LOG_WARN("UnknownMetaEvent::Serialize not implemented");
    }


   std::ostream& operator<<(std::ostream& out, const SequenceNumberEvent& e)
    {
        out << "Sequence Number: {number: " << e.number << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const TextEvent& e)
    {
        out << "Text: {" << e.text << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const CopyrightEvent& e)
    {
        out << "Copyright: {" << e.copyright << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const TrackNameEvent& e)
    {
        out << "Track Name: {" << e.trackName << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const InstrumentNameEvent& e)
    {
        out << "Instrument Name: {" << e.instrumentName << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const LyricEvent& e)
    {
        out << "Lyric: {" << e.lyric << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const MarkerEvent& e)
    {
        out << "Marker: {" << e.marker << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const CuePointEvent& e)
    {
        out << "Cue Point: {" << e.cuePoint << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const ProgramNameEvent& e)
    {
        out << "Program Name: {" << e.programName << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const DeviceNameEvent& e)
    {
        out << "Device Name: {" << e.deviceName << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const ChannelPrefixEvent& e)
    {
        out << "Channel Prefix: {channel: " << static_cast<int>(e.channel) << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const MidiPortEvent& e)
    {
        out << "MIDI Port: {port: " << static_cast<int>(e.port) << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const EndOfTrackEvent&)
    {
        out << "End Of Track";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const SetTempoEvent& e)
    {
        out << "Set Tempo: {microsecondsPerQuarterNote: " << e.microsecondsPerQuarterNote << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const SmpteOffsetEvent& e)
    {
        out << "SMPTE Offset: {hours: " << static_cast<int>(e.hours)
            << ", minutes: " << static_cast<int>(e.minutes)
            << ", seconds: " << static_cast<int>(e.seconds)
            << ", frames: " << static_cast<int>(e.frames)
            << ", subframes: " << static_cast<int>(e.subframes) << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const TimeSignatureEvent& e)
    {
        out << "Time Signature: {numerator: " << static_cast<int>(e.numerator)
            << ", denominatorPower: " << static_cast<int>(e.denominatorPower)
            << ", clocksPerClick: " << static_cast<int>(e.clocksPerClick)
            << ", thirtySecondsPer24Clocks: " << static_cast<int>(e.thirtySecondsPer24Clocks) << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const KeySignatureEvent& e)
    {
        out << "Key Signature: {sharpsOrFlats: " << static_cast<int>(e.sharpsOrFlats)
            << ", minor: " << e.minor << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const SequencerSpecificEvent& e)
    {
        out << "Sequencer Specific: {size: " << e.data.size() << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const UnknownMetaEvent& e)
    {
        out << "Unknown Meta: {type: " << static_cast<int>(e.type) << ", size: " << e.data.size() << "}";
        return out;
    }

} // namespace midi
