#pragma once

// CRC32는 UART로 보낼 때만 맨 뒤에 붙인다.
// Wi-Fi: [KPacketHeader 8 | Payload]
// UART : [KPacketHeader 8 | Payload | CRC32 4]

// 구조체 안에 적으면 KSerializer <<, KDeserializer >>로 보내고 받을 수 있다.
// 적은 순서대로 전송하며, 빠뜨린 필드는 전송되지 않는다.
// 예: K_SERIALIZE_FIELDS(sequence, throttle)
#define K_SERIALIZE_FIELDS(...)                                                                                                            \
    constexpr auto GetFields()                                                                                                             \
    {                                                                                                                                      \
        return std::tie(__VA_ARGS__);                                                                                                      \
    }                                                                                                                                      \
    constexpr auto GetFields() const                                                                                                       \
    {                                                                                                                                      \
        return std::tie(__VA_ARGS__);                                                                                                      \
    }

namespace KDrone
{
enum class KDevice : std::uint8_t
{
    ESP32 = 1,
    STM32 = 2,
    PI5 = 3,
    JETSON = 4,
};

// 전송 타입 : 빅 엔디언
struct KPacketHeader
{
    static constexpr std::uint16_t K_MAGIC = 0x4B43; // ASCII "KC"
    static constexpr std::size_t K_SERIALIZED_SIZE = 8;

    // UART 수신 버퍼 크기의 기준이다. 이보다 긴 payloadSize는 깨진 값으로 보고 버린다.
    static constexpr std::size_t K_MAX_UART_PAYLOAD_SIZE = 256;

    std::uint16_t magic = K_MAGIC;
    std::uint16_t messageId = 0;
    std::uint32_t payloadSize = 0; // 패킷 헤더 뒤에 오는 Payload 길이. UART에서 붙이는 CRC는 포함하지 않는다.
};
} // namespace KDrone
