#include "midi_utils.hpp"

namespace midi {

    void WriteVlq(uint32_t value, std::vector<uint8_t>& output)
    {
        uint8_t buffer[5];
        int count = 0;
        buffer[count++] = value & 0x7F;
        while ((value >>= 7) > 0)
        {
            buffer[count++] = static_cast<uint8_t>((value & 0x7F) | 0x80);
        }
        while (count > 0)
        {
            output.push_back(buffer[--count]);
        }
    }

    void WriteU16(uint32_t value, std::vector<uint8_t>& output)
    {
        output.push_back(static_cast<uint8_t>(value >> 8));
        output.push_back(static_cast<uint8_t>(value & 0xFF));
    }

    void WriteU32(uint32_t value, std::vector<uint8_t>& output)
    {
        output.push_back(static_cast<uint8_t>((value >> 24) & 0xFF));
        output.push_back(static_cast<uint8_t>((value >> 16) & 0xFF));
        output.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));
        output.push_back(static_cast<uint8_t>(value & 0xFF));
    }

    ByteReader::ByteReader(const std::vector<uint8_t>& bytes)
        : m_bytes(bytes){}

    ByteReader::ByteReader(const std::string& file)
    {
        std::ifstream f(file, std::ios::binary);
        if (!f.is_open())
        {
            throw std::runtime_error("Could not open file!");
        }

        m_bytes.assign((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
        f.close();
    }

    bool ByteReader::ConsumeIdentifier(std::string_view identifier)
    {
        auto res = CheckIdentifier(identifier);
        Skip(identifier.size());
        return res;
    }

    uint8_t ByteReader::u8()
    {
        Need(1);
        return m_bytes[m_cursorPos++];
    }

    uint16_t ByteReader::u16()
    {
        const uint8_t high = u8();
        const uint8_t low  = u8();
        return (static_cast<uint16_t>(high) << 8) | static_cast<uint16_t>(low);
    }

    uint32_t ByteReader::u32()
    {
        const uint16_t high = u16();
        const uint16_t low  = u16();
        return (static_cast<uint32_t>(high) << 16) | static_cast<uint32_t>(low);
    }

    std::vector<uint8_t> ByteReader::GetBytes(uint32_t count)
    {
        std::vector<uint8_t> res;
        for (auto i = 0; i < count; i++)
        {
            res.push_back(u8());
        }

        return res;
    }

    uint32_t ByteReader::vlq()
    {
        uint32_t res = 0;
        for (int i = 0; i < 4; i++) // maximum 4 bytes for the delta time.
        {
            uint8_t byte = u8();
            res = (res << 7) | (byte & 0x7F);
            if ((byte & 0x80) == 0) // means it's the final byte of the VLQ
            {
                return res;
            }
        }

        // If we reach this, it means the VLQ is more than 4 bytes, which is not allowed in MIDI
        throw std::runtime_error("Invalid MIDI file: Invalid VLQ");
    }

    uint8_t ByteReader::Peek()
    {
        Need(1);
        return m_bytes[m_cursorPos];
    }

    void ByteReader::Skip(size_t n)
    {
        Need(n);
        m_cursorPos += n;
    }

    size_t ByteReader::GetCursorPos() const
    {
        return m_cursorPos;
    }


    // Private methods
    void ByteReader::Need(size_t n) const
    {
        if (n > m_bytes.size() || m_cursorPos > m_bytes.size() - n)
        {
            throw std::runtime_error("Truncated MIDI file!");
        }
    }

    bool ByteReader::CheckIdentifier(std::string_view identifier) const
    {
        Need(identifier.length());

        if (!std::equal(identifier.begin(), identifier.end(), m_bytes.begin() + m_cursorPos))
        {
            LOG_WARN("Unknown identifier, expected: {}, got: {}", identifier,
                     std::string_view(reinterpret_cast<const char*>(m_bytes.data() + m_cursorPos), identifier.size()));

            return false;
        }

        return true;
    }

} // namespace midi
