#ifndef _ISERIALIZABLE_HPP_
#define _ISERIALIZABLE_HPP_

namespace midi
{

    class ISerializable
    {
    public:
        virtual ~ISerializable() = default;

        virtual void Serialize(std::vector<uint8_t>& output) const = 0;

        // I want to be able to print anything that is serializable
        virtual std::ostream& Print(std::ostream& out) const = 0;

        friend std::ostream& operator<<(std::ostream& out, const ISerializable& thing)
        {
            return thing.Print(out);
        }
    };

} // namespace midi

#endif /* _ISERIALIZABLE_HPP_ */
