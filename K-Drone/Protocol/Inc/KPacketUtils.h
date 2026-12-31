#pragma once

#include "KPacketType.h"

namespace KDrone
{
// messageId 16비트 (ACK, NFY가 둘 다 0이면 REQ)
// |  15 |  14 | 13 ------ 8 | 7 ------- 0 |
// | ACK | NFY |  받는 장치  |  메시지 번호 |
constexpr std::uint16_t K_ACK_BIT = 0x8000;
constexpr std::uint16_t K_NOTIFY_BIT = 0x4000;
constexpr std::uint16_t K_DEVICE_MASK = 0x3F00;

[[nodiscard]] constexpr std::uint16_t MakeAck(const std::uint16_t requestId)
{
    return static_cast<std::uint16_t>(requestId | K_ACK_BIT);
}

[[nodiscard]] constexpr std::uint16_t MakeNotify(const std::uint16_t id)
{
    return static_cast<std::uint16_t>(id | K_NOTIFY_BIT);
}

[[nodiscard]] constexpr bool IsAck(const std::uint16_t messageId)
{
    return (messageId & K_ACK_BIT) != 0;
}

[[nodiscard]] constexpr bool IsNotify(const std::uint16_t messageId)
{
    return (messageId & K_NOTIFY_BIT) != 0;
}

[[nodiscard]] constexpr KDevice GetDevice(const std::uint16_t messageId)
{
    return static_cast<KDevice>((messageId & K_DEVICE_MASK) >> 8);
}

[[nodiscard]] constexpr std::uint16_t SetDevice(const std::uint16_t messageId, const KDevice device)
{
    return static_cast<std::uint16_t>((messageId & ~K_DEVICE_MASK) | (static_cast<std::uint16_t>(device) << 8));
}

[[nodiscard]] constexpr std::uint16_t RemoveDevice(const std::uint16_t messageId)
{
    return static_cast<std::uint16_t>(messageId & ~K_DEVICE_MASK);
}

[[nodiscard]] constexpr KPacketHeader MakeHeader(const KDevice device, const std::uint16_t messageId, const std::uint32_t payloadSize)
{
    KPacketHeader header;
    header.messageId = SetDevice(messageId, device);
    header.payloadSize = payloadSize;
    return header;
}
} // namespace KDrone
