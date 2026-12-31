#include "KDeserializer.h"

#include <bit>

namespace KDrone
{
KDeserializer &KDeserializer::operator>>(float &outValue)
{
    outValue = std::bit_cast<float>(static_cast<std::uint32_t>(Read(sizeof(float))));
    return *this;
}

KDeserializer &KDeserializer::operator>>(double &outValue)
{
    outValue = std::bit_cast<double>(Read(sizeof(double)));
    return *this;
}

KDeserializer &KDeserializer::operator>>(KPacketHeader &outHeader)
{
    *this >> outHeader.magic >> outHeader.messageId >> outHeader.payloadSize;
    if (outHeader.magic != KPacketHeader::K_MAGIC)
    {
        isValid = false;
    }
    return *this;
}

std::span<const std::uint8_t> KDeserializer::ReadBytes(const std::size_t size)
{
    if (!isValid)
    {
        return {};
    }

    const std::size_t remainingSize = buffer.size() - offset;
    if (size > remainingSize)
    {
        isValid = false;
        return {};
    }

    const std::span<const std::uint8_t> bytes = buffer.subspan(offset, size);
    offset += size;
    return bytes;
}

std::string_view KDeserializer::ReadString(const std::size_t inSize)
{
    const std::span<const std::uint8_t> bytes = ReadBytes(inSize);
    return {reinterpret_cast<const char *>(bytes.data()), bytes.size()};
}

std::uint64_t KDeserializer::Read(const std::size_t size)
{
    if (!isValid)
    {
        return 0;
    }

    const std::size_t remainingSize = buffer.size() - offset;
    if (size > remainingSize)
    {
        isValid = false;
        return 0;
    }

    std::uint64_t value = 0;
    for (std::size_t i = 0; i < size; ++i)
    {
        value = (value << 8) | buffer[offset + i];
    }
    offset += size;
    return value;
}
} // namespace KDrone
