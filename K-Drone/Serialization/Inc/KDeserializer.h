#pragma once

#include "KPacketType.h"

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <tuple>
#include <type_traits>

namespace KDrone
{
// 받을 때: 패킷(빅 엔디언) -> 장치 메모리(리틀 엔디언). operator>>에서 변환한다.
class KDeserializer final
{
public:
    explicit KDeserializer(const std::span<const std::uint8_t> _buffer) : buffer(_buffer) {}

    template <typename T>
        requires(std::is_integral_v<T> || std::is_enum_v<T>)
    KDeserializer &operator>>(T &outValue)
    {
        outValue = static_cast<T>(Read(sizeof(T)));
        return *this;
    }

    // K_SERIALIZE_FIELDS를 적은 구조체를 적힌 순서대로 읽는다.
    template <typename T>
        requires requires(T &value) { value.GetFields(); }
    KDeserializer &operator>>(T &outValue)
    {
        std::apply([this](auto &...outFields) { ((*this >> outFields), ...); }, outValue.GetFields());
        return *this;
    }

    KDeserializer &operator>>(float &outValue);
    KDeserializer &operator>>(double &outValue);

    // magic이 다르면 실패로 처리한다.
    KDeserializer &operator>>(KPacketHeader &outHeader);

    // 복사하지 않고 수신 버퍼를 가리킨다. 수신 버퍼를 다시 쓰기 전까지만 유효하다. 실패하면 빈 span이다.
    [[nodiscard]] std::span<const std::uint8_t> ReadBytes(std::size_t size);
    // ReadBytes와 같고 문자열로 돌려준다. '\0'으로 끝나지 않는다.
    [[nodiscard]] std::string_view ReadString(std::size_t inSize);

    [[nodiscard]] bool IsValid() const { return isValid; }

private:
    // 모든 타입을 함수 하나로 처리하려고 가장 큰 8바이트로 돌려준다. 실제로는 size 바이트만 읽는다.
    [[nodiscard]] std::uint64_t Read(std::size_t size);

    std::span<const std::uint8_t> buffer;
    std::size_t offset = 0;
    bool isValid = true;
};
} // namespace KDrone
