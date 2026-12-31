#pragma once

#include "KPacketType.h"

// 구조체 안에 적으면 KSerializer <<, KDeserializer >>로 보내고 받을 수 있다.
// 적은 순서대로 전송하며, 빠뜨린 필드는 전송되지 않는다.
// 예: K_SERIALIZE_FIELDS(sequence, throttle)
#define K_SERIALIZE_FIELDS(...)                                                                                        \
    constexpr auto GetFields()                                                                                         \
    {                                                                                                                  \
        return std::tie(__VA_ARGS__);                                                                                  \
    }                                                                                                                  \
    constexpr auto GetFields() const                                                                                   \
    {                                                                                                                  \
        return std::tie(__VA_ARGS__);                                                                                  \
    }

namespace KDrone
{
// messageId 16비트 (ACK, NFY가 둘 다 0이면 REQ)
// |  15 |  14 | 13 ------ 8 | 7 ------- 0 |
// | ACK | NFY |  받는 장치  |  메시지 번호 |
constexpr std::uint16_t K_ACK_BIT = 0x8000;
constexpr std::uint16_t K_NOTIFY_BIT = 0x4000;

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
    return static_cast<KDevice>((messageId >> 8) & 0x3F);
}
} // namespace KDrone
