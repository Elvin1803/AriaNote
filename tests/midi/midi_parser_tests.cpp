#include <gtest/gtest.h>

#include <midi/midi_parser.hpp>

using Bytes = std::vector<uint8_t>;

namespace header
{
    TEST(MidiParserTest_header, ReadHeader)
    {
        // From http://www.somascape.org/midi/tech/mfile.html
        midi::ByteReader reader(Bytes{
                0x4D, 0x54, 0x68, 0x64, // identifier "MThd"
                0x00, 0x00, 0x00, 0x06, // chunklen = 6
                0x00, 0x01,             // format = 1
                0x00, 0x11,             // ntracks = 17
                0x00, 0x60              // tickdiv = 96 ppqn, metrical time
            });

        auto header = midi::parser::ParseHeader(reader);
        ASSERT_EQ(header.GetFormat(), 1);
        ASSERT_EQ(header.GetNumberOfTracks(), 17);
        const auto tickdiv = header.GetTickdiv();
        const auto* metrical = std::get_if<midi::MetricalTiming>(&tickdiv);
        ASSERT_NE(metrical, nullptr);
        EXPECT_EQ(metrical->ticksPerQuarterNote, 96);
    }
} // namespace header

namespace event
{
    template <typename T>
    const T& GetMidi(const midi::Event& event)
    {
        return std::get<T>(std::get<midi::MidiEvent>(event));
    }

    template <typename T>
    const T& GetMeta(const midi::Event& event)
    {
        return std::get<T>(std::get<midi::MetaEvent>(event));
    }

    // -----------
    // Midi Events
    // -----------
    TEST(MidiParserTest_event, NoteOff)
    {
        midi::ByteReader reader(Bytes{0x3C, 0x40});
        const auto event = midi::parser::ParseMidiEvent(reader, 0x83);
        const auto& e    = GetMidi<midi::NoteOffEvent>(event);

        EXPECT_EQ(e.channel, 3);
        EXPECT_EQ(e.note, 0x3C);
        EXPECT_EQ(e.velocity, 0x40);
        EXPECT_EQ(reader.GetCursorPos(), 2);
    }

    TEST(MidiParserTest_event, NoteOn)
    {
        midi::ByteReader reader(Bytes{0x3C, 0x7F});
        const auto event = midi::parser::ParseMidiEvent(reader, 0x9F);
        const auto& e    = GetMidi<midi::NoteOnEvent>(event);

        EXPECT_EQ(e.channel, 15);
        EXPECT_EQ(e.note, 0x3C);
        EXPECT_EQ(e.velocity, 0x7F);
        EXPECT_EQ(reader.GetCursorPos(), 2);
    }

    TEST(MidiParserTest_event, PolyphonicPressure)
    {
        midi::ByteReader reader(Bytes{0x3C, 0x20});
        const auto event = midi::parser::ParseMidiEvent(reader, 0xA1);
        const auto& e    = GetMidi<midi::PolyphonicPressureEvent>(event);

        EXPECT_EQ(e.channel, 1);
        EXPECT_EQ(e.note, 0x3C);
        EXPECT_EQ(e.pressure, 0x20);
        EXPECT_EQ(reader.GetCursorPos(), 2);
    }

    TEST(MidiParserTest_event, ControllerChange)
    {
        midi::ByteReader reader(Bytes{0x07, 0x64});
        const auto event = midi::parser::ParseMidiEvent(reader, 0xB2);
        const auto& e    = GetMidi<midi::ControllerChangeEvent>(event);

        EXPECT_EQ(e.channel, 2);
        EXPECT_EQ(e.controller, 0x07);
        EXPECT_EQ(e.value, 0x64);
        EXPECT_EQ(reader.GetCursorPos(), 2);
    }

    TEST(MidiParserTest_event, ProgramChange)
    {
        midi::ByteReader reader(Bytes{0x05});
        const auto event = midi::parser::ParseMidiEvent(reader, 0xC4);
        const auto& e    = GetMidi<midi::ProgramChangeEvent>(event);

        EXPECT_EQ(e.channel, 4);
        EXPECT_EQ(e.program, 0x05);
        EXPECT_EQ(reader.GetCursorPos(), 1);
    }

    TEST(MidiParserTest_event, ChannelPressure)
    {
        midi::ByteReader reader(Bytes{0x30});
        const auto event = midi::parser::ParseMidiEvent(reader, 0xD5);
        const auto& e    = GetMidi<midi::ChannelPressureEvent>(event);

        EXPECT_EQ(e.channel, 5);
        EXPECT_EQ(e.pressure, 0x30);
        EXPECT_EQ(reader.GetCursorPos(), 1);
    }

    TEST(MidiParserTest_event, PitchBend)
    {
        midi::ByteReader reader(Bytes{0x01, 0x40});
        const auto event = midi::parser::ParseMidiEvent(reader, 0xE6);
        const auto& e    = GetMidi<midi::PitchBendEvent>(event);

        EXPECT_EQ(e.channel, 6);
        EXPECT_EQ(e.value, 0x2001);
        EXPECT_EQ(reader.GetCursorPos(), 2);
    }

    // -----------
    // Meta Events
    // -----------
    template <typename T>
    void ExpectTextEvent(uint8_t type, std::string T::*member)
    {
        SCOPED_TRACE(static_cast<int>(type));

        // We just create an arbitrary text (totally arbitrary yes)
        midi::ByteReader reader(Bytes{type, 0x04, 'm', 'd', 'h', 'm'});
        const auto event = midi::parser::ParseMetaEvent(reader);

        EXPECT_EQ(GetMeta<T>(event).*member, "mdhm");
        EXPECT_EQ(reader.GetCursorPos(), 6);
    }

    TEST(MidiParserTest_event, TextEvents)
    {
        ExpectTextEvent(0x01, &midi::TextEvent::text);
        ExpectTextEvent(0x02, &midi::CopyrightEvent::copyright);
        ExpectTextEvent(0x03, &midi::TrackNameEvent::trackName);
        ExpectTextEvent(0x04, &midi::InstrumentNameEvent::instrumentName);
        ExpectTextEvent(0x05, &midi::LyricEvent::lyric);
        ExpectTextEvent(0x06, &midi::MarkerEvent::marker);
        ExpectTextEvent(0x07, &midi::CuePointEvent::cuePoint);
        ExpectTextEvent(0x08, &midi::ProgramNameEvent::programName);
        ExpectTextEvent(0x09, &midi::DeviceNameEvent::deviceName);
    }

    TEST(MidiParserTest_event, SequenceNumber)
    {
        midi::ByteReader reader(Bytes{0x00, 0x02, 0x01, 0x02});
        const auto event = midi::parser::ParseMetaEvent(reader);

        EXPECT_EQ(GetMeta<midi::SequenceNumberEvent>(event).number, 0x0102);
        EXPECT_EQ(reader.GetCursorPos(), 4);
    }

    TEST(MidiParserTest_event, ChannelPrefix)
    {
        midi::ByteReader reader(Bytes{0x20, 0x01, 0x0F});
        const auto event = midi::parser::ParseMetaEvent(reader);

        EXPECT_EQ(GetMeta<midi::ChannelPrefixEvent>(event).channel, 15);
        EXPECT_EQ(reader.GetCursorPos(), 3);
    }

    TEST(MidiParserTest_event, MidiPort)
    {
        midi::ByteReader reader(Bytes{0x21, 0x01, 0x02});
        const auto event = midi::parser::ParseMetaEvent(reader);

        EXPECT_EQ(GetMeta<midi::MidiPortEvent>(event).port, 2);
        EXPECT_EQ(reader.GetCursorPos(), 3);
    }

    TEST(MidiParserTest_event, EndOfTrack)
    {
        midi::ByteReader reader(Bytes{0x2F, 0x00});
        const auto event = midi::parser::ParseMetaEvent(reader);

        EXPECT_NO_THROW(GetMeta<midi::EndOfTrackEvent>(event));
        EXPECT_EQ(reader.GetCursorPos(), 2);
    }

    TEST(MidiParserTest_event, SetTempo)
    {
        midi::ByteReader reader(Bytes{0x51, 0x03, 0x07, 0xA1, 0x20});
        const auto event = midi::parser::ParseMetaEvent(reader);

        EXPECT_EQ(GetMeta<midi::SetTempoEvent>(event).microsecondsPerQuarterNote, 500000);
        EXPECT_EQ(reader.GetCursorPos(), 5);
    }

    TEST(MidiParserTest_event, SmpteOffset)
    {
        midi::ByteReader reader(Bytes{0x54, 0x05, 1, 2, 3, 4, 5});
        const auto event = midi::parser::ParseMetaEvent(reader);
        const auto& e    = GetMeta<midi::SmpteOffsetEvent>(event);

        EXPECT_EQ(e.hours, 1);
        EXPECT_EQ(e.minutes, 2);
        EXPECT_EQ(e.seconds, 3);
        EXPECT_EQ(e.frames, 4);
        EXPECT_EQ(e.subframes, 5);
        EXPECT_EQ(reader.GetCursorPos(), 7);
    }

    TEST(MidiParserTest_event, TimeSignature)
    {
        midi::ByteReader reader(Bytes{0x58, 0x04, 06, 03, 36, 8});
        const auto event = midi::parser::ParseMetaEvent(reader);
        const auto& e    = GetMeta<midi::TimeSignatureEvent>(event);

        EXPECT_EQ(e.numerator, 6);
        EXPECT_EQ(e.denominatorPower, 3);
        EXPECT_EQ(e.clocksPerClick, 36);
        EXPECT_EQ(e.thirtySecondsPer24Clocks, 8);
        EXPECT_EQ(reader.GetCursorPos(), 6);
    }

    TEST(MidiParserTest_event, KeySignature)
    {
        midi::ByteReader reader(Bytes{0x59, 0x02, 0xFD, 0x01});
        const auto event = midi::parser::ParseMetaEvent(reader);
        const auto& e    = GetMeta<midi::KeySignatureEvent>(event);

        EXPECT_EQ(e.sharpsOrFlats, -3);
        EXPECT_TRUE(e.minor);
        EXPECT_EQ(reader.GetCursorPos(), 4);
    }

    TEST(MidiParserTest_event, SequencerSpecific)
    {
        midi::ByteReader reader(Bytes{0x7F, 0x02, 0x41, 0x10});
        const auto event = midi::parser::ParseMetaEvent(reader);

        EXPECT_EQ(GetMeta<midi::SequencerSpecificEvent>(event).data, (Bytes{0x41, 0x10}));
        EXPECT_EQ(reader.GetCursorPos(), 4);
    }

    TEST(MidiParserTest_event, UnknownType1)
    {
        midi::ByteReader reader(Bytes{0x60, 0x02, 0xAA, 0xBB});
        const auto event = midi::parser::ParseMetaEvent(reader);
        const auto& e    = GetMeta<midi::UnknownMetaEvent>(event);

        EXPECT_EQ(static_cast<uint8_t>(e.type), 0x60);
        EXPECT_EQ(e.data, (Bytes{0xAA, 0xBB}));
        EXPECT_EQ(reader.GetCursorPos(), 4);
    }

    TEST(MidiParserTest_event, UnknownType2)
    {
        midi::ByteReader reader(Bytes{0x51, 0x02, 0x07, 0xA1});
        const auto event = midi::parser::ParseMetaEvent(reader);
        const auto& e    = GetMeta<midi::UnknownMetaEvent>(event);

        EXPECT_EQ(static_cast<uint8_t>(e.type), 0x51);
        EXPECT_EQ(e.data, (Bytes{0x07, 0xA1}));
        EXPECT_EQ(reader.GetCursorPos(), 4);
    }

    // -----------
    // SysEx Event
    // -----------
    TEST(MidiParserTest_event, SysExF0)
    {
        midi::ByteReader reader(Bytes{0x04, 0x43, 0x12, 0x00, 0xF7});
        const auto event = midi::parser::ParseSysExEvent(reader, 0xF0);
        const auto& e    = std::get<midi::SysExEvent>(event);

        EXPECT_EQ(e.status, 0xF0);
        EXPECT_EQ(e.message, std::string("\x43\x12\x00\xF7", 4));
        EXPECT_EQ(reader.GetCursorPos(), 5);
    }

    TEST(MidiParserTest_event, SysExF7)
    {
        midi::ByteReader reader(Bytes{0x00});
        const auto event = midi::parser::ParseSysExEvent(reader, 0xF7);
        const auto& e    = std::get<midi::SysExEvent>(event);

        EXPECT_EQ(e.status, 0xF7);
        EXPECT_TRUE(e.message.empty());
    }
} // namespace event

namespace exceptions
{
    TEST(MidiParserTest_exceptions, MidiEventTruncated)
    {
        midi::ByteReader reader(Bytes{0x3C});
        EXPECT_THROW(midi::parser::ParseMidiEvent(reader, 0x90), std::runtime_error);
    }

    TEST(MidiParserTest_exceptions, MidiEventInvalidStatus)
    {
        midi::ByteReader reader(Bytes{0x00, 0x00});
        EXPECT_THROW(midi::parser::ParseMidiEvent(reader, 0xF1), std::runtime_error);
    }

    TEST(MidiParserTest_exceptions, SysExTruncated)
    {
        midi::ByteReader reader(Bytes{0x03, 0x43});
        EXPECT_THROW(midi::parser::ParseSysExEvent(reader, 0xF0), std::runtime_error);
    }

    TEST(MidiParserTest_exceptions, MetaTruncated)
    {
        midi::ByteReader reader(Bytes{0x51, 0x03, 0x07});
        EXPECT_THROW(midi::parser::ParseMetaEvent(reader), std::runtime_error);
    }
} // namespace exceptions
