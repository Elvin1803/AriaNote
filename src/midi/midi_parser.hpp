#ifndef _MIDI_PARSER_H_
#define _MIDI_PARSER_H_

#include <cstdint>
#include <optional>

#include "midi_utils.hpp"

#include "chunk/event/event.hpp"
#include "chunk/header_chunk.hpp"
#include "chunk/track_chunk.hpp"

namespace midi {
namespace parser {

    HeaderChunk ParseHeader(ByteReader& midiReader);
    TrackChunk ParseTrack(ByteReader& midiReader, uint32_t chunkEndPos);

    TrackChunk BuildTrackChunk(const std::vector<TrackEvent>& events);

    Event ParseEvent(ByteReader& midiReader, uint8_t& runningStatus);
    std::optional<Event> ParseLiveEvent(ByteReader& midiReader);

    Event ParseMidiEvent(ByteReader& midiReader, uint8_t statusByte);
    Event ParseSysExEvent(ByteReader& midiReader, uint8_t statusByte);
    Event ParseMetaEvent(ByteReader& midiReader);

} // namespace parser
} // namespace midi

#endif /* _MIDI_PARSER_H_ */
