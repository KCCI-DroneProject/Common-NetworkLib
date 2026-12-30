#include "KSerializer.h"

namespace KDrone
{
KSerializer &KSerializer::operator<<(const float value)
{
    return *this << std::bit_cast<std::uint32_t>(value);
}

KSerializer &KSerializer::operator<<(const double value)
{
    return *this << std::bit_cast<std::uint64_t>(value);
}

KSerializer &KSerializer::operator<<(const KPacketHeader &header)
{
    return *this << header.magic << header.messageId << header.payloadSize;
}

void KSerializer::Write(const std::uint64_t value, const std::size_t size)
{
    if (!isValid)
    {
        return;
    }

    const std::size_t remainingSize = buffer.size() - offset;
    if (size > remainingSize)
    {
        isValid = false;
        return;
    }

    for (std::size_t i = 0; i < size; ++i)
    {
        buffer[offset + i] = static_cast<std::uint8_t>(value >> (8 * (size - 1 - i)));
    }
    offset += size;
}
} // namespace KDrone
