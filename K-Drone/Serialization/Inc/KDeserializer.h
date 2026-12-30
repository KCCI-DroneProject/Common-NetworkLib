#pragma once

#include "KPacketType.h"

namespace KDrone
{
// 받을 때: 패킷(빅 엔디언) -> 장치 메모리(리틀 엔디언). operator>>에서 변환한다.
class KDeserializer final
{
public:
    explicit KDeserializer(const std::span<const std::uint8_t> _buffer) : buffer(_buffer)
    {
    }

    template <typename T>
        requires(std::is_integral_v<T> || std::is_enum_v<T>)
    KDeserializer &operator>>(T &outValue)
    {
        outValue = static_cast<T>(Read(sizeof(T)));
        return *this;
    }

    KDeserializer &operator>>(float &outValue);
    KDeserializer &operator>>(double &outValue);

    // magic이 다르면 실패로 처리한다.
    KDeserializer &operator>>(KPacketHeader &outHeader);

    [[nodiscard]] bool IsValid() const
    {
        return isValid;
    }

private:
    // 모든 타입을 함수 하나로 처리하려고 가장 큰 8바이트로 돌려준다. 실제로는 size 바이트만 읽는다.
    [[nodiscard]] std::uint64_t Read(std::size_t size);

    std::span<const std::uint8_t> buffer;
    std::size_t offset = 0;
    bool isValid = true;
};
} // namespace KDrone
