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
        void ParseTrack(FileReader& midiReader, uint16_t& currentTrackNumber);

        Event ParseEvent(FileReader& midiReader, uint8_t& runningStatus);

        Event ParseMidiEvent(FileReader& midiReader, uint8_t statusByte);
        Event ParseSysExEvent(FileReader& midiReader);
        Event ParseMetaEvent(FileReader& midiReader);

        /*
         * For a variable length quantity, only the bottom 7 bits of each of these bytes contributes towards it, the top
         * bit being used to indicate (when it is set) that another byte follows. In our case, we assume the quantity
         * is stored using no more than 4 bytes.
         * Otherwise, the code will throw a runtime error.
         */
        uint32_t ParseVariableLengthQuantity(FileReader& midiReader);

    private:
        HeaderChunk m_headerChunk;
        std::vector<TrackChunk> m_trackChunks;
    };

} // namespace midi

#endif /* _MIDI_REPRESENTATION_HPP_ */
