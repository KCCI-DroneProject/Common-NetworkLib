#include "KFrameAssembler.h"

#include "KDeserializer.h"

#include <algorithm>

namespace KDrone
{
// 이보다 더 뒤처진 번호는 늦은 조각이 아니라 보내는 장치가 재부팅한 것으로 본다.
constexpr std::uint16_t K_MAX_LATE_FRAMES = 30;

bool KFrameAssembler::TryCompleteFrame(const std::span<const std::uint8_t> inPayload)
{
    KFrameHeader header;
    KDeserializer deserializer(inPayload);
    deserializer >> header;
    const std::span<const std::uint8_t> chunk = deserializer.ReadBytes(header.chunkSize);
    if (!deserializer.IsValid())
    {
        return false;
    }

    if (chunk.empty() || chunk.size() > KFrameHeader::K_MAX_CHUNK_SIZE || header.chunkIndex >= header.chunkCount)
    {
        return false;
    }

    // 조각 번호로 위치를 정하므로 마지막 조각 말고는 꽉 차 있어야 한다.
    const bool isLastChunk = header.chunkIndex == header.chunkCount - 1;
    if (!isLastChunk && chunk.size() != KFrameHeader::K_MAX_CHUNK_SIZE)
    {
        return false;
    }

    const std::size_t chunkOffset = header.chunkIndex * KFrameHeader::K_MAX_CHUNK_SIZE;
    if (chunkOffset + chunk.size() > frameBuffer.size())
    {
        return false;
    }

    if (chunkCount == 0 || header.frameId != frameId)
    {
        if (IsLateFrame(header.frameId))
        {
            return false;
        }

        // 모으던 프레임을 버리고 새 프레임을 시작한다.
        hasChunk.fill(false);
        frameSize = 0;
        frameId = header.frameId;
        chunkCount = header.chunkCount;
        receivedCount = 0;
    }

    if (header.chunkCount != chunkCount || hasChunk[header.chunkIndex])
    {
        return false;
    }

    std::copy(chunk.begin(), chunk.end(), frameBuffer.begin() + chunkOffset);
    hasChunk[header.chunkIndex] = true;
    frameSize += chunk.size();
    ++receivedCount;
    return receivedCount == chunkCount;
}

std::span<const std::uint8_t> KFrameAssembler::GetFrame() const
{
    if (chunkCount == 0 || receivedCount != chunkCount)
    {
        return {};
    }
    return frameBuffer.first(frameSize);
}

bool KFrameAssembler::IsLateFrame(const std::uint16_t receivedFrameId) const
{
    if (chunkCount == 0)
    {
        return false;
    }

    // 65535 다음에 0으로 돌아가도 차이가 맞게 나오도록 16비트로 계산한다.
    const std::uint16_t lateFrames = static_cast<std::uint16_t>(frameId - receivedFrameId);
    return lateFrames <= K_MAX_LATE_FRAMES;
}
} // namespace KDrone
