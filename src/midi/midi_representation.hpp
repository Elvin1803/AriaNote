#ifndef _MIDI_REPRESENTATION_HPP_
#define _MIDI_REPRESENTATION_HPP_

#include <string>
#include <vector>

#include "midi_utils.hpp"

#include "chunk/header_chunk.hpp"
#include "chunk/track_chunk.hpp"

namespace midi
{

    class MidiRepresentation
    {
    public:
        MidiRepresentation();
        explicit MidiRepresentation(ByteReader& midiReader);
        explicit MidiRepresentation(const std::string& file);

        const HeaderChunk& GetHeaderChunk() const;
        const std::vector<TrackChunk>& GetTrackChunks() const;

    private:
        void FromBytes(ByteReader& midiReader);

    private:
        HeaderChunk m_headerChunk;
        std::vector<TrackChunk> m_trackChunks;
    };

    void Serialize(const MidiRepresentation& rep, std::vector<uint8_t>& output);

} // namespace midi

#endif /* _MIDI_REPRESENTATION_HPP_ */
