#pragma once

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
    std::uint16_t messageId = 0; // KProtocol.h의 K_REQ_, K_ACK_, K_NFY_ 상수
    std::uint32_t payloadSize = 0; // 패킷 헤더 뒤에 오는 Payload 길이. UART에서 붙이는 CRC는 포함하지 않는다.
};
} // namespace KDrone
