#ifndef _ISERIALIZABLE_HPP_
#define _ISERIALIZABLE_HPP_

namespace midi
{

    class ISerializable
    {
    public:
        virtual ~ISerializable() = default;

        virtual void Serialize(std::vector<uint8_t>& output) const = 0;
    };

} // namespace midi

#endif /* _ISERIALIZABLE_HPP_ */
