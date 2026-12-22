#include "header_chunk.hpp"

#include "midi/midi_utils.hpp"

namespace midi
{

    const uint16_t HeaderChunk::GetFormat() const
    {
        return m_format;
    }

    const uint16_t HeaderChunk::GetNumberOfTracks() const
    {
        return m_ntracks;
    }

    const TickDivision HeaderChunk::GetTickdiv() const
    {
        return m_tickdiv;
    }

    void HeaderChunk::SetFormat(uint16_t format)
    {
        m_format = format;
    }

    void HeaderChunk::SetNumberOfTracks(uint16_t ntracks)
    {
        m_ntracks = ntracks;
    }

    void HeaderChunk::SetTickdiv(TickDivision tickdiv)
    {
        m_tickdiv = tickdiv;
    }

    void Serialize(const MetricalTiming& t, std::vector<uint8_t>& output)
    {
        WriteU16((t.ticksPerQuarterNote & 0x7FFF), output); // Bit 15 = 0 to indicate the metrical timing
    }

    void Serialize(const TimeCodeTiming& t, std::vector<uint8_t>& output)
    {
        output.push_back(static_cast<uint8_t>(-static_cast<int8_t>(t.fps))); // stored as 2's complement, bit 15 = 1
        output.push_back(t.subframeResolution);
    }

    void Serialize(const HeaderChunk& chunk, std::vector<uint8_t>& output)
    {
        // Push the header identifier
        output.push_back('M');
        output.push_back('T');
        output.push_back('h');
        output.push_back('d');

        WriteU32(6, output); // length of 6

        WriteU16(chunk.GetFormat(), output);
        WriteU16(chunk.GetNumberOfTracks(), output);

        Serialize(chunk.GetTickdiv(), output);
    }

    std::ostream& operator<<(std::ostream& out, const MetricalTiming& t)
    {
        out << "MetricalTiming: {ticksPerQuarterNote: " << t.ticksPerQuarterNote << "}";
        return out;
    }

    std::ostream& operator<<(std::ostream& out, const TimeCodeTiming& t)
    {
        out << "MetricalTiming: {fps: " << static_cast<int>(t.fps)
            << ", subframeResolution: " << static_cast<int>(t.subframeResolution) << "}";

        return out;
    }

    std::ostream& operator<<(std::ostream& out, const HeaderChunk& chunk)
    {
        out << "Header Chunk: {Format: " << chunk.m_format
            << ", Number of tracks: " << chunk.m_ntracks
            << ", " << chunk.m_tickdiv << "}";

        return out;
    }

} // namespace midi
