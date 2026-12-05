#ifndef _HEADER_CHUNK_HPP_
#define _HEADER_CHUNK_HPP_

#include "midi/iserializable.hpp"

namespace midi
{
    class TickDivision : ISerializable
    {
        virtual std::ostream& Print(std::ostream& out) const = 0;

        friend std::ostream& operator<<(std::ostream& out, const TickDivision& tickdiv)
        {
            return tickdiv.Print(out);
        }
    };

    class MetricalTiming final : public TickDivision
    {
    public:
        MetricalTiming(uint16_t ticksPerQuarterNote)
            : m_ticksPerQuarterNote(ticksPerQuarterNote) {}

        /*
         * - Bit 15 = 0 (Metrical timing)
         *
         * - Bits 0 - 14 are a 15-bit number indicating the number of sub-divisions of a quarter note
         */
        virtual void Serialize(std::vector<uint8_t>& output) const override;

        virtual std::ostream& Print(std::ostream& out) const override
        {
            out << "MetricalTiming: {ticksPerQuarterNote: " << m_ticksPerQuarterNote << "}";
            return out;
        }

    private:
        uint16_t m_ticksPerQuarterNote = 96; // Quarter note == Noire en français
    };

    class TimeCodeTiming final : public TickDivision
    {
    public:
        TimeCodeTiming(uint8_t fps, uint8_t subframeResolution)
            : m_fps(fps), m_subframeResolution(subframeResolution) {}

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
        virtual void Serialize(std::vector<uint8_t>& output) const override;

        virtual std::ostream& Print(std::ostream& out) const override
        {
            out << "MetricalTiming: {fps: " << m_fps
                << ", subframeResolution: " << m_subframeResolution << "}";

            return out;
        }

    private:
        uint8_t m_fps = 24;
        uint8_t m_subframeResolution = 4;
    };


    /*
     * The Header chunk (identifier = MThd) has a fixed length and contains a few global properties pertaining to the
     * file as a whole. It should be the first chunk in the file, and this should be the only occurrence.
     */
    class HeaderChunk final : public ISerializable
    {
    public:
        virtual void Serialize(std::vector<uint8_t>& output) const override;

        uint16_t GetFormat();
        uint16_t GetNumberOfTracks();
        const TickDivision* GetTickdiv();

        void SetFormat(uint16_t format);
        void SetNumberOfTracks(uint16_t ntracks);
        void SetTickdiv(std::unique_ptr<TickDivision> tickdiv);

        friend std::ostream& operator<<(std::ostream& out, const HeaderChunk& h)
        {
            out << "Header Chunk: {Format: " << h.m_format
                << ", Number of tracks: " << h.m_ntracks
                << ", ";

            if (h.m_tickdiv)
            {
                out << *h.m_tickdiv;
            }
            else
            {
                out << "nullptr";
            }

            out << "}";

            return out;
        }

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
        std::unique_ptr<TickDivision> m_tickdiv = nullptr;
    };

} // namespace midi

#endif /* _HEADER_CHUNK_HPP_ */
