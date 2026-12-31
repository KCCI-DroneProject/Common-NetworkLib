#pragma once

#include "KPacketType.h"

#include <array>
#include <cstdint>
#include <span>

namespace KDrone
{
// messageId 16비트 (ACK, NFY가 둘 다 0이면 REQ)
// |  15 |  14 | 13 ------ 8 | 7 ------- 0 |
// | ACK | NFY |  받는 장치  |  메시지 번호 |
constexpr std::uint16_t K_ACK_BIT = 0x8000;
constexpr std::uint16_t K_NOTIFY_BIT = 0x4000;
constexpr std::uint16_t K_DEVICE_MASK = 0x3F00;

constexpr std::uint32_t K_CRC32_POLYNOMIAL = 0xEDB88320;

// CRC32 Lookup Table 생성 constexpr 함수
[[nodiscard]] constexpr std::array<std::uint32_t, 256> MakeCrc32Table()
{
    std::array<std::uint32_t, 256> table{};
    for (std::uint32_t i = 0; i < table.size(); ++i)
    {
        std::uint32_t crc = i;
        for (int bit = 0; bit < 8; ++bit)
        {
            const bool isLowestBitSet = (crc & 1) != 0;
            crc >>= 1;
            if (isLowestBitSet)
            {
                crc ^= K_CRC32_POLYNOMIAL;
            }
        }
        table[i] = crc;
    }
    return table;
}

// 플래시 1KB. CalculateCrc32를 부르는 장치에만 들어간다.
inline constexpr std::array<std::uint32_t, 256> K_CRC32_TABLE = MakeCrc32Table();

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

// 표준 CRC-32(이더넷, zip, Python zlib.crc32와 같은 결과). UART 패킷의 헤더와 Payload 전체를 넣는다.
[[nodiscard]] constexpr std::uint32_t CalculateCrc32(const std::span<const std::uint8_t> inBytes)
{
    std::uint32_t crc = 0xFFFFFFFF;
    for (const std::uint8_t byte : inBytes)
    {
        crc = (crc >> 8) ^ K_CRC32_TABLE[(crc ^ byte) & 0xFF];
    }
    return ~crc;
}
} // namespace KDrone
