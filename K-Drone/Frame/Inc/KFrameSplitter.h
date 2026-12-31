#pragma once

#include "KPacketType.h"

#include <cstddef>
#include <cstdint>
#include <span>

namespace KDrone
{
// JPEG 한 장을 여러 패킷으로 나눈다. JPEG는 가리키기만 하므로 다 보낼 때까지 유지해야 한다.
class KFrameSplitter final
{
public:
    KFrameSplitter(KDevice inDevice, std::uint16_t inFrameId, std::span<const std::uint8_t> inJpeg);

    // JPEG가 비었거나 K_MAX_FRAME_SIZE보다 크면 0이다.
    [[nodiscard]] std::uint8_t GetChunkCount() const { return chunkCount; }

    // inChunkIndex번째 조각을 바로 전송할 수 있는 패킷으로 만들고 크기를 돌려준다. 실패하면 0이다.
    [[nodiscard]] std::size_t WritePacket(std::uint8_t inChunkIndex, std::span<std::uint8_t> outPacketBuffer) const;

    // 다음 조각을 순서대로 패킷으로 만든다. 다 만들었거나 실패하면 0이다.
    [[nodiscard]] std::size_t WriteNextPacket(std::span<std::uint8_t> outPacketBuffer);

private:
    std::span<const std::uint8_t> jpeg;
    KDevice device;
    std::uint16_t frameId;
    std::uint8_t chunkCount = 0;
    std::uint8_t nextChunkIndex = 0;
};
} // namespace KDrone
