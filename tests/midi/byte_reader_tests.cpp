#include <gtest/gtest.h>

#include <midi/midi_utils.hpp>

using Bytes = std::vector<uint8_t>;

namespace basic
{
    TEST(ByteReaderTest_basic, ReadU8)
    {
        midi::ByteReader reader(Bytes{0x01, 0x23, 0x45, 0x67}); // 67 6767 6767
        EXPECT_EQ(reader.u8(), 0x01);
        EXPECT_EQ(reader.GetCursorPos(), 1);
        EXPECT_EQ(reader.u8(), 0x23);
        EXPECT_EQ(reader.GetCursorPos(), 2);
        EXPECT_EQ(reader.u8(), 0x45);
        EXPECT_EQ(reader.GetCursorPos(), 3);
        EXPECT_EQ(reader.u8(), 0x67); // 67 67 67 6 76 7 676 7676767
        EXPECT_EQ(reader.GetCursorPos(), 4);
    }

    TEST(ByteReaderTest_basic, ReadU16)
    {
        midi::ByteReader reader(Bytes{0x01, 0x23, 0x45, 0x67}); // 67 6767 6767
        EXPECT_EQ(reader.u16(), 0x0123);
        EXPECT_EQ(reader.GetCursorPos(), 2);
        EXPECT_EQ(reader.u16(), 0x4567);
        EXPECT_EQ(reader.GetCursorPos(), 4);
    }

    TEST(ByteReaderTest_basic, ReadU32)
    {
        midi::ByteReader reader(Bytes{0x01, 0x23, 0x45, 0x67}); // 67 6767 6767
        EXPECT_EQ(reader.u32(), 0x01234567);
        EXPECT_EQ(reader.GetCursorPos(), 4);
    }
} // namespace basic

/*
 * Tests from http://www.somascape.org/midi/tech/mfile.html
 */
namespace vlq
{
    TEST(ByteReaderTest_vlq, DecodeVlq1)
    {
        midi::ByteReader reader(Bytes{0x00});
        EXPECT_EQ(reader.vlq(), 0x00000000);
    }

    TEST(ByteReaderTest_vlq, DecodeVlq2)
    {
        midi::ByteReader reader(Bytes{0x40});
        EXPECT_EQ(reader.vlq(), 0x00000040);
    }

    TEST(ByteReaderTest_vlq, DecodeVlq3)
    {
        midi::ByteReader reader(Bytes{0x7F});
        EXPECT_EQ(reader.vlq(), 0x0000007F);
    }

    TEST(ByteReaderTest_vlq, DecodeVlq4)
    {
        midi::ByteReader reader(Bytes{0x81, 0x00});
        EXPECT_EQ(reader.vlq(), 0x00000080);
    }

    TEST(ByteReaderTest_vlq, DecodeVlq5)
    {
        midi::ByteReader reader(Bytes{0xC0, 0x00});
        EXPECT_EQ(reader.vlq(), 0x00002000);
    }

    TEST(ByteReaderTest_vlq, DecodeVlq6)
    {
        midi::ByteReader reader(Bytes{0xFF, 0x7F});
        EXPECT_EQ(reader.vlq(), 0x00003FFF);
    }

    TEST(ByteReaderTest_vlq, DecodeVlq7)
    {
        midi::ByteReader reader(Bytes{0x81, 0x80, 0x00});
        EXPECT_EQ(reader.vlq(), 0x00004000);
    }

    TEST(ByteReaderTest_vlq, DecodeVlq8)
    {
        midi::ByteReader reader(Bytes{0xC0, 0x80, 0x00});
        EXPECT_EQ(reader.vlq(), 0x00100000);
    }

    TEST(ByteReaderTest_vlq, DecodeVlq9)
    {
        midi::ByteReader reader(Bytes{0xFF, 0xFF, 0x7F});
        EXPECT_EQ(reader.vlq(), 0x001FFFFF);
    }

    TEST(ByteReaderTest_vlq, DecodeVlq10)
    {
        midi::ByteReader reader(Bytes{0x81, 0x80, 0x80, 0x00});
        EXPECT_EQ(reader.vlq(), 0x00200000);
    }

    TEST(ByteReaderTest_vlq, DecodeVlq11)
    {
        midi::ByteReader reader(Bytes{0xC0, 0x80, 0x80, 0x00});
        EXPECT_EQ(reader.vlq(), 0x08000000);
    }

    TEST(ByteReaderTest_vlq, DecodeVlq12)
    {
        midi::ByteReader reader(Bytes{0xFF, 0xFF, 0xFF, 0x7F});
        EXPECT_EQ(reader.vlq(), 0x0FFFFFFF);
    }
} // namespace vlq

namespace peek
{
    TEST(ByteReaderTest_peek, Peek1)
    {
        midi::ByteReader reader(Bytes{0xFF, 0xFF, 0xFF, 0x7F});
        EXPECT_EQ(reader.Peek(), 0x0FF);
        EXPECT_EQ(reader.GetCursorPos(), 0);
        EXPECT_EQ(reader.Peek(), 0x0FF);
        EXPECT_EQ(reader.GetCursorPos(), 0);
    }
} // namespace peek

namespace skip
{
    TEST(ByteReaderTest_skip, Skip1)
    {
        midi::ByteReader reader(Bytes{0x01, 0x23, 0x45, 0x67});
        reader.Skip(2);
        EXPECT_EQ(reader.Peek(), 0x045);
        reader.Skip(1);
        EXPECT_EQ(reader.GetCursorPos(), 3);
        EXPECT_NO_THROW(reader.Skip(0));
    }
} // namespace peek

namespace identifier
{
    TEST(ByteReaderTest_identifier, ConsumeHeaderIdentifier)
    {
        midi::ByteReader reader(Bytes{'M', 'T', 'h', 'd'});

        EXPECT_TRUE(reader.ConsumeIdentifier("MThd"));
        EXPECT_EQ(reader.GetCursorPos(), 4);
    }

    TEST(ByteReaderTest_identifier, ConsumeUnknownIdentifier)
    {
        midi::ByteReader reader(Bytes{'P', 'M', 'M', 'M'});

        EXPECT_FALSE(reader.ConsumeIdentifier("MTrk"));
        EXPECT_EQ(reader.GetCursorPos(), 4);
    }
} // namespace identifier

namespace file
{
    TEST(ByteReaderTest_file, file1)
    {
        midi::ByteReader reader(std::string(TEST_DATA_DIR) + "/test.mid");
        EXPECT_TRUE(reader.ConsumeIdentifier("MThd"));
        EXPECT_EQ(reader.GetCursorPos(), 4);
    }

    TEST(ByteReaderTest_file, file2)
    {
        midi::ByteReader reader(std::string(TEST_DATA_DIR) + "/Kaiten.mid");
        EXPECT_TRUE(reader.ConsumeIdentifier("MThd"));
        EXPECT_EQ(reader.GetCursorPos(), 4);
    }
} // namespace file

namespace exceptions
{
    TEST(ByteReaderTest_exceptions, ReadU8)
    {
        midi::ByteReader reader(Bytes{});
        EXPECT_THROW(reader.u8(), std::runtime_error);
    }

    TEST(ByteReaderTest_exceptions, ReadU16)
    {
        midi::ByteReader reader(Bytes{0x01});
        EXPECT_THROW(reader.u16(), std::runtime_error);
    }

    TEST(ByteReaderTest_exceptions, ReadU32)
    {
        midi::ByteReader reader(Bytes{0x01, 0x23, 0x45});
        EXPECT_THROW(reader.u32(), std::runtime_error);
    }

    TEST(ByteReaderTest_vlq, Vlq)
    {
        midi::ByteReader reader(Bytes{0xFF, 0xFF, 0xFF, 0xFF, 0x7F});
        EXPECT_THROW(reader.vlq(), std::runtime_error);
    }

    TEST(ByteReaderTest_exceptions, Peek)
    {
        midi::ByteReader reader(Bytes{});
        EXPECT_THROW(reader.Peek(), std::runtime_error);
    }

    TEST(ByteReaderTest_exceptions, Skip)
    {
        midi::ByteReader reader(Bytes{0x01, 0x02});
        reader.Skip(1);
        EXPECT_THROW(reader.Skip(2), std::runtime_error);
        EXPECT_THROW(reader.Skip(std::numeric_limits<std::size_t>::max()), std::runtime_error);
    }

    TEST(ByteReaderTest_exceptions, ConsumeIdentifier)
    {
        midi::ByteReader reader(Bytes{'M', 'T'});

        EXPECT_THROW(reader.ConsumeIdentifier("MThd"), std::runtime_error);
    }

    TEST(ByteReaderTest_exceptions, fileNotFound)
    {
        EXPECT_THROW(midi::ByteReader("meguca.mid"), std::runtime_error);
    }
} // namespace exceptions
