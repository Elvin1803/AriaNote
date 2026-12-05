#ifndef _MIDI_REPRESENTATION_HPP_
#define _MIDI_REPRESENTATION_HPP_

#include "chunk/header_chunk.hpp"
#include "chunk/track_chunk.hpp"
#include "midi_utils.hpp"

namespace midi
{

    class MidiRepresentation
    {
    public:
        MidiRepresentation();
        MidiRepresentation(const std::string& file);

    private:
        void ParseFile(const std::string& file);

        void ParseHeader(FileReader& midiReader);
        void ParseTrack(FileReader& midiReader);

    private:
        HeaderChunk m_headerChunk;
        std::vector<TrackChunk> m_trackChunks;
    };

} // namespace midi

#endif /* _MIDI_REPRESENTATION_HPP_ */
