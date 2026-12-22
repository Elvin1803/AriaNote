#include <gtest/gtest.h>

#include "midi/chunk/event/midi_event.hpp"
#include "midi/midi_parser.hpp"
#include "midi/midi_representation.hpp"

using Bytes = std::vector<uint8_t>;

namespace
{
    template <typename T>
    Bytes Serialize(const T& e)
    {
        Bytes out;
        midi::Serialize(e, out);
        return out;
    }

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

    template <typename T>
    void ExpectTextEvent(uint8_t type, std::string T::*member)
    {
        SCOPED_TRACE(static_cast<int>(type));

        T e;
        e.*member = "mdhm";

        EXPECT_EQ(Serialize(e), (Bytes{0xFF, type, 0x04, 'm', 'd', 'h', 'm'}));
    }
} // namespace

namespace event
{
    TEST(MidiSerializerTest_event, NoteOff)
    {
        EXPECT_EQ(Serialize(midi::NoteOffEvent{3, 0x3C, 0x40}), (Bytes{0x83, 0x3C, 0x40}));
    }

    TEST(MidiSerializerTest_event, NoteOn)
    {
        EXPECT_EQ(Serialize(midi::NoteOnEvent{15, 0x3C, 0x7F}), (Bytes{0x9F, 0x3C, 0x7F}));
    }

    TEST(MidiSerializerTest_event, PolyphonicPressure)
    {
        EXPECT_EQ(Serialize(midi::PolyphonicPressureEvent{1, 0x3C, 0x20}), (Bytes{0xA1, 0x3C, 0x20}));
    }

    TEST(MidiSerializerTest_event, ControllerChange)
    {
        EXPECT_EQ(Serialize(midi::ControllerChangeEvent{2, 0x07, 0x64}), (Bytes{0xB2, 0x07, 0x64}));
    }

    TEST(MidiSerializerTest_event, ProgramChange)
    {
        EXPECT_EQ(Serialize(midi::ProgramChangeEvent{4, 0x05}), (Bytes{0xC4, 0x05}));
    }

    TEST(MidiSerializerTest_event, ChannelPressure)
    {
        EXPECT_EQ(Serialize(midi::ChannelPressureEvent{5, 0x30}), (Bytes{0xD5, 0x30}));
    }

    TEST(MidiSerializerTest_event, PitchBend)
    {
        EXPECT_EQ(Serialize(midi::PitchBendEvent{6, 0x2001}), (Bytes{0xE6, 0x01, 0x40}));
        EXPECT_EQ(Serialize(midi::PitchBendEvent{0, 0x2000}), (Bytes{0xE0, 0x00, 0x40}));
    }

    TEST(MidiSerializerTest_event, TextEvents)
    {
        ExpectTextEvent<midi::TextEvent>(0x01, &midi::TextEvent::text);
        ExpectTextEvent<midi::CopyrightEvent>(0x02, &midi::CopyrightEvent::copyright);
        ExpectTextEvent<midi::TrackNameEvent>(0x03, &midi::TrackNameEvent::trackName);
        ExpectTextEvent<midi::InstrumentNameEvent>(0x04, &midi::InstrumentNameEvent::instrumentName);
        ExpectTextEvent<midi::LyricEvent>(0x05, &midi::LyricEvent::lyric);
        ExpectTextEvent<midi::MarkerEvent>(0x06, &midi::MarkerEvent::marker);
        ExpectTextEvent<midi::CuePointEvent>(0x07, &midi::CuePointEvent::cuePoint);
        ExpectTextEvent<midi::ProgramNameEvent>(0x08, &midi::ProgramNameEvent::programName);
        ExpectTextEvent<midi::DeviceNameEvent>(0x09, &midi::DeviceNameEvent::deviceName);
    }

    TEST(MidiSerializerTest_event, TextLongerThan127)
    {
        midi::TextEvent e{std::string(200, 'a')}; // This is to test the vlqs

        Bytes expected{0xFF, 0x01, 0x81, 0x48};
        expected.insert(expected.end(), 200, 'a');

        EXPECT_EQ(Serialize(e), expected);
    }

    TEST(MidiSerializerTest_event, EmptyText)
    {
        EXPECT_EQ(Serialize(midi::TextEvent{""}), (Bytes{0xFF, 0x01, 0x00}));
    }

    TEST(MidiSerializerTest_event, SequenceNumber)
    {
        EXPECT_EQ(Serialize(midi::SequenceNumberEvent{0x0102}), (Bytes{0xFF, 0x00, 0x02, 0x01, 0x02}));
    }

    TEST(MidiSerializerTest_event, ChannelPrefix)
    {
        EXPECT_EQ(Serialize(midi::ChannelPrefixEvent{15}), (Bytes{0xFF, 0x20, 0x01, 0x0F}));
    }

    TEST(MidiSerializerTest_event, MidiPort)
    {
        EXPECT_EQ(Serialize(midi::MidiPortEvent{2}), (Bytes{0xFF, 0x21, 0x01, 0x02}));
    }

    TEST(MidiSerializerTest_event, EndOfTrack)
    {
        EXPECT_EQ(Serialize(midi::EndOfTrackEvent{}), (Bytes{0xFF, 0x2F, 0x00}));
    }

    TEST(MidiSerializerTest_event, SetTempo)
    {
        EXPECT_EQ(Serialize(midi::SetTempoEvent{500000}), (Bytes{0xFF, 0x51, 0x03, 0x07, 0xA1, 0x20}));
    }

    TEST(MidiSerializerTest_event, SmpteOffset)
    {
        EXPECT_EQ(Serialize(midi::SmpteOffsetEvent{1, 2, 3, 4, 5}), (Bytes{0xFF, 0x54, 0x05, 1, 2, 3, 4, 5}));
    }

    TEST(MidiSerializerTest_event, TimeSignature)
    {
        EXPECT_EQ(Serialize(midi::TimeSignatureEvent{6, 3, 36, 8}), (Bytes{0xFF, 0x58, 0x04, 6, 3, 36, 8}));
    }

    TEST(MidiSerializerTest_event, KeySignature)
    {
        EXPECT_EQ(Serialize(midi::KeySignatureEvent{-3, true}), (Bytes{0xFF, 0x59, 0x02, 0xFD, 0x01}));
        EXPECT_EQ(Serialize(midi::KeySignatureEvent{2, false}), (Bytes{0xFF, 0x59, 0x02, 0x02, 0x00}));
    }

    TEST(MidiSerializerTest_event, SequencerSpecific)
    {
        EXPECT_EQ(Serialize(midi::SequencerSpecificEvent{Bytes{0x41, 0x10}}), (Bytes{0xFF, 0x7F, 0x02, 0x41, 0x10}));
        EXPECT_EQ(Serialize(midi::SequencerSpecificEvent{}), (Bytes{0xFF, 0x7F, 0x00}));
    }

    TEST(MidiSerializerTest_event, UnknownType1)
    {
        midi::UnknownMetaEvent e{static_cast<midi::MetaEventType>(0x60), Bytes{0xAA, 0xBB}};
        EXPECT_EQ(Serialize(e), (Bytes{0xFF, 0x60, 0x02, 0xAA, 0xBB}));
    }

    TEST(MidiSerializerTest_event, UnknownType2)
    {
        midi::UnknownMetaEvent e{static_cast<midi::MetaEventType>(0x51), Bytes{0x07, 0xA1}};
        EXPECT_EQ(Serialize(e), (Bytes{0xFF, 0x51, 0x02, 0x07, 0xA1}));
    }
} // namespace event

namespace header
{
    TEST(MidiSerializerTest_header, MetricalTiming)
    {
        EXPECT_EQ(Serialize(midi::MetricalTiming{480}), (Bytes{0x01, 0xE0}));
    }

    TEST(MidiSerializerTest_header, TimeCodeTiming)
    {
        EXPECT_EQ(Serialize(midi::TimeCodeTiming{25, 40}), (Bytes{0xE7, 0x28}));
    }

    TEST(MidiSerializerTest_header, WriteHeader)
    {
        // From http://www.somascape.org/midi/tech/mfile.html
        midi::HeaderChunk header;
        header.SetFormat(1);
        header.SetNumberOfTracks(17);
        header.SetTickdiv(midi::MetricalTiming{96});

        EXPECT_EQ(Serialize(header), (Bytes{
                                   0x4D, 0x54, 0x68, 0x64, // identifier "MThd"
                                   0x00, 0x00, 0x00, 0x06, // chunklen = 6
                                   0x00, 0x01,             // format = 1
                                   0x00, 0x11,             // ntracks = 17
                                   0x00, 0x60              // tickdiv = 96 ppqn, metrical time
                               }));
    }
} // namespace header

namespace track
{
    TEST(MidiSerializerTest_track, EmptyTrack)
    {
        midi::TrackChunk chunk;

        EXPECT_EQ(Serialize(chunk), (Bytes{0x4D, 0x54, 0x72, 0x6B, 0x00, 0x00, 0x00, 0x04, 0x00, 0xFF, 0x2F, 0x00}));
    }

    const Bytes oneNoteTrack
    {
        0x4D, 0x54, 0x72, 0x6B,       // "MTrk"
        0x00, 0x00, 0x00, 0x0D,       // length = 13
        0x00, 0x90, 0x3C, 0x64,       // delta 0,   NoteOn  ch0 note 60 vel 100
        0x83, 0x60, 0x80, 0x3C, 0x00, // delta 480, NoteOff ch0 note 60 vel 0
        0x00, 0xFF, 0x2F, 0x00        // delta 0,   EndOfTrack
    };

    TEST(MidiSerializerTest_track, SingleNote)
    {
        midi::TrackChunk chunk;
        chunk.AddNote(midi::Note{0, 60, 100, 0, 480});

        EXPECT_EQ(Serialize(chunk), (Bytes{
                    0x4D, 0x54, 0x72, 0x6B,       // "MTrk"
                    0x00, 0x00, 0x00, 0x0D,       // length = 13
                    0x00, 0x90, 0x3C, 0x64,       // delta 0,   NoteOn  ch0 note 60 vel 100
                    0x83, 0x60, 0x80, 0x3C, 0x00, // delta 480, NoteOff ch0 note 60 vel 0
                    0x00, 0xFF, 0x2F, 0x00        // delta 0,   EndOfTrack
                }));
    }

    TEST(MidiSerializerTest_track, NotesAddedOutOfOrder)
    {
        midi::TrackChunk chunk;
        chunk.AddNote(midi::Note{0, 62, 100, 100, 100}); // later note added first
        chunk.AddNote(midi::Note{0, 60, 100, 0, 100});

        EXPECT_EQ(Serialize(chunk), (Bytes{
                    0x4D, 0x54, 0x72, 0x6B, // "MTrk"
                    0x00, 0x00, 0x00, 0x14, // length = 20
                    0x00, 0x90, 0x3C, 0x64, // delta 0,   NoteOn 60
                    0x64, 0x80, 0x3C, 0x00, // delta 100, NoteOff 60
                    0x00, 0x90, 0x3E, 0x64, // delta 0,   NoteOn 62
                    0x64, 0x80, 0x3E, 0x00, // delta 100, NoteOff 62
                    0x00, 0xFF, 0x2F, 0x00, // delta 0,   EndOfTrack
                }));
    }

    TEST(MidiSerializerTest_track, NoteOffBeforeNoteOnAtSameTick)
    {
        midi::TrackChunk chunk;
        chunk.AddNote(midi::Note{0, 60, 100, 0, 100});
        chunk.AddNote(midi::Note{0, 60, 100, 100, 100});

        EXPECT_EQ(Serialize(chunk), (Bytes{
                    0x4D, 0x54, 0x72, 0x6B,
                    0x00, 0x00, 0x00, 0x14,
                    0x00, 0x90, 0x3C, 0x64, // delta 0   NoteOn
                    0x64, 0x80, 0x3C, 0x00, // delta 100 NoteOff
                    0x00, 0x90, 0x3C, 0x64, // delta 0   NoteOn
                    0x64, 0x80, 0x3C, 0x00, // delta 100 NoteOff
                    0x00, 0xFF, 0x2F, 0x00,
                }));
    }

    TEST(MidiSerializerTest_track, OtherEventsAreMergedWithNotes)
    {
        midi::TrackChunk chunk;
        chunk.AddNote(midi::Note{0, 60, 100, 0, 1});
        chunk.AddEvent(0, midi::Event{midi::MetaEvent{midi::SetTempoEvent{500000}}});

        EXPECT_EQ(Serialize(chunk), (Bytes{
                    0x4D, 0x54, 0x72, 0x6B, 0x00, 0x00, 0x00, 0x13,
                    0x00, 0xFF, 0x51, 0x03, 0x07, 0xA1, 0x20, // delta 0 SetTempo
                    0x00, 0x90, 0x3C, 0x64,                   // delta 0 NoteOn
                    0x01, 0x80, 0x3C, 0x00,                   // delta 1 NoteOff
                    0x00, 0xFF, 0x2F, 0x00,
                }));
    }

    TEST(MidiSerializerTest_track, FromParsedEvents)
    {
        std::vector<midi::TrackEvent> events;
        events.push_back({0, midi::Event{midi::MidiEvent{midi::NoteOnEvent{0, 60, 100}}}});
        events.push_back({480, midi::Event{midi::MidiEvent{midi::NoteOnEvent{0, 60, 0}}}}); // velocity 0 = NoteOff
        events.push_back({480, midi::Event{midi::MetaEvent{midi::EndOfTrackEvent{}}}});

        const auto chunk = midi::parser::BuildTrackChunk(events);

        EXPECT_EQ(Serialize(chunk), oneNoteTrack);
    }
} // namespace track

namespace file
{
    // Bruh this is so bad, but basically parse a file, export it, parse it again, and check that both outputs are the
    // same...
    void CheckSerializeFileOutput(const std::string& file)
    {
        midi::ByteReader fileReader(std::string(TEST_DATA_DIR) + file);
        midi::MidiRepresentation repFile(fileReader);
        Bytes outFile;
        Serialize(repFile, outFile);

        midi::ByteReader bytesReader(outFile);
        midi::MidiRepresentation repBytes(bytesReader);
        Bytes outBytes;
        Serialize(repBytes, outBytes);

        EXPECT_EQ(outFile, outBytes);
    }

    TEST(MidiSerializerTest_file, file1)
    {
        CheckSerializeFileOutput("/test.mid");
    }

    TEST(MidiSerializerTest_file, file2)
    {
        CheckSerializeFileOutput("/Kaiten.mid");
    }
} // namespace file
