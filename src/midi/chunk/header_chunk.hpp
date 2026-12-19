#ifndef _HEADER_CHUNK_HPP_
#define _HEADER_CHUNK_HPP_

#include <cstdint>
#include <ostream>
#include <variant>
#include <vector>

namespace midi
{

    struct MetricalTiming
    {
        uint16_t ticksPerQuarterNote; // Quarter note == Noire en français

        friend std::ostream& operator<<(std::ostream& out, const MetricalTiming& t);
    };

    struct TimeCodeTiming
    {
        uint8_t fps;
        uint8_t subframeResolution;

        friend std::ostream& operator<<(std::ostream& out, const TimeCodeTiming& t);
    };

    using TickDivision = std::variant<MetricalTiming, TimeCodeTiming>;


    /*
     * The Header chunk (identifier = MThd) has a fixed length and contains a few global properties pertaining to the
     * file as a whole. It should be the first chunk in the file, and this should be the only occurrence.
     */
    class HeaderChunk
    {
    public:
        const uint16_t GetFormat() const;
        const uint16_t GetNumberOfTracks() const;
        const TickDivision GetTickdiv() const;

        void SetFormat(uint16_t format);
        void SetNumberOfTracks(uint16_t ntracks);
        void SetTickdiv(TickDivision tickdiv);

        friend std::ostream& operator<<(std::ostream& out, const HeaderChunk& chunk);

    private:
        /*
         * - format type = 0
         * The MIDI file contains just a single MTrk chunk, that can potentially contain multi-channel MIDI data.
         *
         * - format type = 1
         * The file contains two or more MTrk chunks (as specified by the following parameter, ntracks) that are to be
         * played simultaneously, i.e. analogous to a mulitrack tape recorder. The first track is a tempo track that
         * should only contain tempo related Meta events (i.e. no actual MIDI data) – this is clarified later. This is
         * the most commonly used format, as the various instrumental parts within a composition can be stored in
         * separate tracks, allowing for easier editing. It is possible to store multi-channel data in a track, though
         * it is more usual to keep data relevant to a single MIDI channel in each track.
         *
         * - format type = 2
         * The file contains one or more MTrk chunks (as specified by the following parameter, ntracks) that are
         * intended to be played independently, i.e. analogous to a drum machine's pattern memory. A format 2 file can
         * be likened to multiple format 0 files all wrapped up in a single file.
         */
        uint16_t m_format = 0;

        /*
         * For a format 0 MIDI file, ntracks can only be '1'.
         *
         * For format 1 or 2 files, ntracks can be any value. There is no limitation as far as the file format is
         * concerned, though sequencer software will generally impose a limit. If you were to attempt to load a MIDI
         * file containing more tracks than your sequencer can handle, it should load as many as it is able to, ignoring
         * the remainder.
         *
         * Naturally the actual number of MTrk chunks following this MThd chunk should be the same as the value
         * specified here for ntracks.
         */
        uint16_t m_ntracks = 1;

        /*
         * Specifies the meaning of the delta-times
         */
        TickDivision m_tickdiv;
    };

    /*
     * - Bit 15 = 0 (Metrical timing)
     *
     * - Bits 0 - 14 are a 15-bit number indicating the number of sub-divisions of a quarter note
     */
    void Serialize(const MetricalTiming& t, std::vector<uint8_t>& output);
    /*
     * - Bit 15 = 1 (timecode timing)
     *
     * - Bits 8 - 14  specifies the number of frames per second (fps), and will be one of the four SMPTE standards:
     * 24, 25, 29 or 30, though expressed as a negative value (using 2's complement notation).
     *
     * - Bits 0 - 7 (the second byte) specifies the sub-frame resolution, i.e. the number of sub-divisions of a
     * frame. Typical values are 4 (corresponding to MIDI Time Code), 8, 10, 80 (corresponding to SMPTE bit
     * resolution), or 100.
     */
    void Serialize(const TimeCodeTiming& t, std::vector<uint8_t>& output);

    void Serialize(const HeaderChunk& chunk, std::vector<uint8_t>& output);

} // namespace midi

#endif /* _HEADER_CHUNK_HPP_ */
