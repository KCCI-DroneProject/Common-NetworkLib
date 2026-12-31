#pragma once

#include "KPacketType.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace KDrone
{
// 받은 조각을 모아 JPEG 한 장으로 합친다. 순서가 바뀌거나 중복된 조각도 처리한다.
// 다음 프레임이 오면 덜 모인 프레임은 버린다.
class KFrameAssembler final
{
public:
    explicit KFrameAssembler(const std::span<std::uint8_t> outFrameBuffer) : frameBuffer(outFrameBuffer) {}

    // KPacketHeader 뒤의 Payload를 넣는다. 이 조각으로 프레임이 완성되면 true이다.
    [[nodiscard]] bool TryCompleteFrame(std::span<const std::uint8_t> inPayload);

    // 완성된 JPEG. 완성되지 않았으면 비어 있다. 다음 TryCompleteFrame 호출 전까지만 유효하다.
    [[nodiscard]] std::span<const std::uint8_t> GetFrame() const;

private:
    [[nodiscard]] bool IsLateFrame(std::uint16_t receivedFrameId) const;

    std::span<std::uint8_t> frameBuffer;
    std::array<bool, KFrameHeader::K_MAX_CHUNK_COUNT> hasChunk{};
    std::size_t frameSize = 0;
    std::uint16_t frameId = 0;
    std::uint8_t chunkCount = 0; // 0이면 아직 받은 프레임이 없다.
    std::uint8_t receivedCount = 0;
};
} // namespace KDrone
