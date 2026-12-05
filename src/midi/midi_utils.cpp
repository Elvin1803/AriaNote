#include "midi_utils.hpp"

#include "midi_format.hpp"

namespace midi {

    FileReader::FileReader(const std::string& file)
    {
        std::ifstream f(file, std::ios::binary);
        if (!f.is_open())
        {
            throw std::runtime_error("Could not open file!");
        }

        m_bytes.assign((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
        f.close();
    }

    bool FileReader::ConsumeHeaderIdentifier()
    {
        if (!CheckIdentifier(s_headerIdentifier))
        {
            return false;
        }

        Skip(s_headerIdentifier.size());
        return true;
    }

    bool FileReader::ConsumeTrackIdentifier()
    {
        if (!CheckIdentifier(s_trackIdentifier))
        {
            return false;
        }

        Skip(s_trackIdentifier.size());
        return true;
    }

    uint8_t FileReader::u8()
    {
        Need(1);
        return m_bytes[m_cursorPos++];
    }

    uint16_t FileReader::u16()
    {
        return (static_cast<uint16_t>(u8()) << 8) | static_cast<uint16_t>(u8());
    }

    uint32_t FileReader::u32()
    {
        return (static_cast<uint32_t>(u16()) << 16) | static_cast<uint32_t>(u16());
    }

    uint8_t FileReader::Peek()
    {
        Need(1);
        return m_bytes[m_cursorPos];
    }

    void FileReader::Skip(size_t n)
    {
        Need(n);
        m_cursorPos += n;
    }

    size_t FileReader::GetCursorPos() const
    {
        return m_cursorPos;
    }


    // Private methods
    void FileReader::Need(size_t n) const
    {
        if (n > m_bytes.size() || m_cursorPos > m_bytes.size() - n)
        {
            throw std::runtime_error("Truncated MIDI file!");
        }
    }

    bool FileReader::CheckIdentifier(std::string_view identifier) const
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
