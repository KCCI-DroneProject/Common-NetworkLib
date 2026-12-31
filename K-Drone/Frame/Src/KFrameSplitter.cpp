#include "KFrameSplitter.h"

#include "KProtocol.h"
#include "KSerializer.h"

#include <algorithm>

namespace KDrone
{
KFrameSplitter::KFrameSplitter(const KDevice inDevice, const std::uint16_t inFrameId, const std::span<const std::uint8_t> inJpeg)
    : jpeg(inJpeg), device(inDevice), frameId(inFrameId)
{
    if (jpeg.empty() || jpeg.size() > KFrameHeader::K_MAX_FRAME_SIZE)
    {
        return;
    }

    // 나누어떨어지지 않으면 올림한다.
    chunkCount = static_cast<std::uint8_t>(1 + (jpeg.size() - 1) / KFrameHeader::K_MAX_CHUNK_SIZE);
}

std::size_t KFrameSplitter::WritePacket(const std::uint8_t inChunkIndex, const std::span<std::uint8_t> outPacketBuffer) const
{
    if (inChunkIndex >= chunkCount)
    {
        return 0;
    }

    const std::size_t chunkOffset = inChunkIndex * KFrameHeader::K_MAX_CHUNK_SIZE;
    const std::size_t chunkSize = std::min(jpeg.size() - chunkOffset, KFrameHeader::K_MAX_CHUNK_SIZE);

    KFrameHeader frameHeader;
    frameHeader.frameId = frameId;
    frameHeader.chunkIndex = inChunkIndex;
    frameHeader.chunkCount = chunkCount;
    frameHeader.chunkSize = static_cast<std::uint16_t>(chunkSize);

    const std::size_t payloadSize = KFrameHeader::K_SERIALIZED_SIZE + chunkSize;
    KSerializer serializer(outPacketBuffer);
    serializer << MakeHeader(device, K_NFY_SEND_FRAME, static_cast<std::uint32_t>(payloadSize)) << frameHeader
               << jpeg.subspan(chunkOffset, chunkSize);
    return serializer.IsValid() ? serializer.GetSize() : 0;
}

std::size_t KFrameSplitter::WriteNextPacket(const std::span<std::uint8_t> outPacketBuffer)
{
    const std::size_t packetSize = WritePacket(nextChunkIndex, outPacketBuffer);
    if (packetSize > 0)
    {
        ++nextChunkIndex;
    }
    return packetSize;
}
} // namespace KDrone
