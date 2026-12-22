#include "meta_event.hpp"

#include "midi/midi_utils.hpp"

namespace midi {

    namespace
    {
        // FF type
        void WriteHeader(MetaEventType type, std::vector<uint8_t>& output)
        {
            output.push_back(0xFF);
            output.push_back(static_cast<uint8_t>(type));
        }

        // FF type len bytes
        void WriteBytes(MetaEventType type, const std::vector<uint8_t>& data, size_t size, std::vector<uint8_t>& output)
        {
            WriteHeader(type, output);
            WriteVlq(static_cast<uint32_t>(size), output);
            output.insert(output.end(), data.begin(), data.end());
        }

        // FF type len text
        void WriteText(MetaEventType type, const std::string& text, std::vector<uint8_t>& output)
        {
            WriteHeader(type, output);
            WriteVlq(static_cast<uint32_t>(text.length()), output);
            output.insert(output.end(), text.begin(), text.end());
        }
    } // namespace

    void Serialize(const SequenceNumberEvent& e, std::vector<uint8_t>& output)
    {
        WriteHeader(MetaEventType::SequenceNumber, output);
        output.push_back(0x02);
        WriteU16(e.number, output);
    }

    void Serialize(const TextEvent& e, std::vector<uint8_t>& output)
    {
        WriteText(MetaEventType::Text, e.text, output);
    }

    void Serialize(const CopyrightEvent& e, std::vector<uint8_t>& output)
    {
        WriteText(MetaEventType::Copyright, e.copyright, output);
    }

    void Serialize(const TrackNameEvent& e, std::vector<uint8_t>& output)
    {
        WriteText(MetaEventType::TrackName, e.trackName, output);
    }

    void Serialize(const InstrumentNameEvent& e, std::vector<uint8_t>& output)
    {
        WriteText(MetaEventType::InstrumentName, e.instrumentName, output);
    }

    void Serialize(const LyricEvent& e, std::vector<uint8_t>& output)
    {
        WriteText(MetaEventType::Lyric, e.lyric, output);
    }

    void Serialize(const MarkerEvent& e, std::vector<uint8_t>& output)
    {
        WriteText(MetaEventType::Marker, e.marker, output);
    }

    void Serialize(const CuePointEvent& e, std::vector<uint8_t>& output)
    {
        WriteText(MetaEventType::CuePoint, e.cuePoint, output);
    }

    void Serialize(const ProgramNameEvent& e, std::vector<uint8_t>& output)
    {
        WriteText(MetaEventType::ProgramName, e.programName, output);
    }

    void Serialize(const DeviceNameEvent& e, std::vector<uint8_t>& output)
    {
        WriteText(MetaEventType::DeviceName, e.deviceName, output);
    }

    void Serialize(const ChannelPrefixEvent& e, std::vector<uint8_t>& output)
    {
        WriteHeader(MetaEventType::ChannelPrefix, output);
        output.push_back(0x01);
        output.push_back(e.channel);
    }

    void Serialize(const MidiPortEvent& e, std::vector<uint8_t>& output)
    {
        WriteHeader(MetaEventType::MidiPort, output);
        output.push_back(0x01);
        output.push_back(e.port);
    }

    void Serialize(const EndOfTrackEvent&, std::vector<uint8_t>& output)
    {
        WriteHeader(MetaEventType::EndOfTrack, output);
        output.push_back(0x00);
    }

    void Serialize(const SetTempoEvent& e, std::vector<uint8_t>& output)
    {
        WriteHeader(MetaEventType::SetTempo, output);
        output.push_back(0x03);
        output.push_back(static_cast<uint8_t>((e.microsecondsPerQuarterNote >> 16) & 0xFF));
        output.push_back(static_cast<uint8_t>((e.microsecondsPerQuarterNote >> 8) & 0xFF));
        output.push_back(static_cast<uint8_t>(e.microsecondsPerQuarterNote & 0xFF));
    }

    void Serialize(const SmpteOffsetEvent& e, std::vector<uint8_t>& output)
    {
        WriteHeader(MetaEventType::SmpteOffset, output);
        output.push_back(0x05);
        output.push_back(e.hours);
        output.push_back(e.minutes);
        output.push_back(e.seconds);
        output.push_back(e.frames);
        output.push_back(e.subframes);
    }

    void Serialize(const TimeSignatureEvent& e, std::vector<uint8_t>& output)
    {
        WriteHeader(MetaEventType::TimeSignature, output);
        output.push_back(0x04);
        output.push_back(e.numerator);
        output.push_back(e.denominatorPower);
        output.push_back(e.clocksPerClick);
        output.push_back(e.thirtySecondsPer24Clocks);
    }

    void Serialize(const KeySignatureEvent& e, std::vector<uint8_t>& output)
    {
        WriteHeader(MetaEventType::KeySignature, output);
        output.push_back(0x02);
        output.push_back(static_cast<uint8_t>(e.sharpsOrFlats)); // stored as 2's complement
        output.push_back(e.minor ? 1 : 0);
    }

    void Serialize(const SequencerSpecificEvent& e, std::vector<uint8_t>& output)
    {
        WriteBytes(MetaEventType::SequencerSpecific, e.data, e.data.size(), output);
    }

    void Serialize(const UnknownMetaEvent& e, std::vector<uint8_t>& output)
    {
        WriteBytes(e.type, e.data, e.data.size(), output);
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
