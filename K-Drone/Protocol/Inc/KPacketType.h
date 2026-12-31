#pragma once

#include <cstddef>
#include <cstdint>
#include <tuple>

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

// 영상 패킷: [KPacketHeader 8 | KFrameHeader 6 | JPEG 조각]
struct KFrameHeader
{
    static constexpr std::size_t K_SERIALIZED_SIZE = 6;
    static constexpr std::size_t K_MAX_PACKET_SIZE = 1200; // Wi-Fi에서 IP 단편화가 생기지 않는 크기
    static constexpr std::size_t K_MAX_CHUNK_SIZE = K_MAX_PACKET_SIZE - KPacketHeader::K_SERIALIZED_SIZE - K_SERIALIZED_SIZE; // 1,186바이트
    static constexpr std::size_t K_MAX_CHUNK_COUNT = 255;                                 // chunkCount(uint8_t)의 최댓값
    static constexpr std::size_t K_MAX_FRAME_SIZE = K_MAX_CHUNK_SIZE * K_MAX_CHUNK_COUNT; // JPEG 한 장 최대 302,430바이트(약 302KB)

    std::uint16_t frameId = 0;
    std::uint8_t chunkIndex = 0; // 0부터 chunkCount - 1까지
    std::uint8_t chunkCount = 0;
    std::uint16_t chunkSize = 0; // 이 패킷에 담긴 JPEG 조각 길이

    K_SERIALIZE_FIELDS(frameId, chunkIndex, chunkCount, chunkSize)
};
} // namespace KDrone
