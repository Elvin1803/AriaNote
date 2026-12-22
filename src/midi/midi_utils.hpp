#ifndef _MIDI_UTILS_HPP_
#define _MIDI_UTILS_HPP_

#include <cstdint>
#include <ostream>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace midi
{

    template <typename>
    struct IsVariant : std::false_type {};

    template <typename... Ts>
    struct IsVariant<std::variant<Ts...>> : std::true_type {};

    template <typename T, typename V>
    const T* TryGetEventAsType(const V& variant)
    {
        return std::visit(
            [](const auto& alternative) -> const T* {
                using A = std::decay_t<decltype(alternative)>;
                if constexpr (std::is_same_v<A, T>)
                {
                    return &alternative;
                }
                // because the variant can hold a variant
                // un train peut en cacher un autre type of shit
                else if constexpr (IsVariant<A>::value)
                {
                    return TryGetEventAsType<T>(alternative);
                }
                else
                {
                    return nullptr;
                }
            },
            variant);
    }

    /*
     * This helps print variants
     */
    template <typename... Ts>
    std::ostream& operator<<(std::ostream& out, const std::variant<Ts...>& v)
    {
        std::visit([&out](const auto& e) {out << e;}, v);
        return out;
    }

    /*
     * Helpers for serializing
     */
    template <typename... Ts>
    void Serialize(const std::variant<Ts...>& v, std::vector<uint8_t>& output)
    {
        std::visit([&output](const auto& e) {Serialize(e, output);}, v);
    }
    void WriteVlq(uint32_t value, std::vector<uint8_t>& output);
    void WriteU16(uint32_t value, std::vector<uint8_t>& output);
    void WriteU32(uint32_t value, std::vector<uint8_t>& output);

    /*
     * This class will help decode a file or a byte array as MIDI format.
     */
    class ByteReader
    {
    public:
        explicit ByteReader(const std::vector<uint8_t>& bytes);
        explicit ByteReader(const std::string& file);

        /*
         * Assumes the next bytes are the Header/Track Chunk identifier, and consumes them.
         */
        bool ConsumeIdentifier(std::string_view identifier);

        /*
         * Read the next byte(s) and consumes them.
         * Note that the MIDI format uses big-endian format (MSB first).
         */
        uint8_t u8();
        uint16_t u16();
        uint32_t u32();

        /*
         * Consumes the next *count* bytes and returns them in a vector.
         */
        std::vector<uint8_t> GetBytes(uint32_t count);

        /*
         * For a variable length quantity, only the bottom 7 bits of each of these bytes contributes towards it, the top
         * bit being used to indicate (when it is set) that another byte follows. In our case, we assume the quantity
         * is stored using no more than 4 bytes.
         * Otherwise, the code will throw a runtime error.
         */
        uint32_t vlq();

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
