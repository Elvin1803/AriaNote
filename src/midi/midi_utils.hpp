#ifndef _MIDI_UTILS_HPP_
#define _MIDI_UTILS_HPP_

namespace midi
{

    template <typename... Ts>
    std::ostream& operator<<(std::ostream& out, const std::variant<Ts...>& v)
    {
        std::visit([&out](const auto& e) {out << e;}, v);
        return out;
    }


    class FileReader
    {
    public:
        FileReader(const std::string& file);

        /*
         * Assumes the next bytes are the Header/Track Chunk identifier, and consumes them.
         */
        bool ConsumeHeaderIdentifier();
        bool ConsumeTrackIdentifier();

        /*
         * Read the next byte(s) and consumes them.
         * Note that the MIDI format uses big-endian format (MSB first).
         */
        uint8_t u8();
        uint16_t u16();
        uint32_t u32();

        /*
         * Returns the current byte, does not consume it.
         */
        uint8_t Peek();

        /*
         * Skip the next n bytes.
         */
        void Skip(size_t n);

        size_t GetCursorPos() const;

    private:
        /*
         * Checks that the next n bytes are available. Throws otherwise.
         */
        void Need(size_t n) const;

        /*
         * Checks that the next bytes matches the identifier given as parameter.
         */
        bool CheckIdentifier(std::string_view identifier) const;

    private:
        std::vector<uint8_t> m_bytes;
        size_t m_cursorPos = 0;
    };

} // namespace midi

#endif /* _MIDI_UTILS_HPP_ */
