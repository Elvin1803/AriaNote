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
