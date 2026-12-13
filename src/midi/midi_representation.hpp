#ifndef _MIDI_REPRESENTATION_HPP_
#define _MIDI_REPRESENTATION_HPP_

#include <string>
#include <vector>

#include "chunk/header_chunk.hpp"
#include "chunk/track_chunk.hpp"

namespace midi
{

    class MidiRepresentation
    {
    public:
        MidiRepresentation();
        MidiRepresentation(const std::string& file);

    private:
        void ParseFile(const std::string& file);

    private:
        HeaderChunk m_headerChunk;
        std::vector<TrackChunk> m_trackChunks;
    };

} // namespace midi

#endif /* _MIDI_REPRESENTATION_HPP_ */
