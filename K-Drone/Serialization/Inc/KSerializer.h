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
// 보낼 때: 장치 메모리(리틀 엔디언) -> 패킷(빅 엔디언). operator<<에서 변환한다.
class KSerializer final
{
public:
    explicit KSerializer(const std::span<std::uint8_t> _buffer) : buffer(_buffer) {}

    template <typename T>
        requires(std::is_integral_v<T> || std::is_enum_v<T>)
    KSerializer &operator<<(const T value)
    {
        Write(static_cast<std::uint64_t>(value), sizeof(T));
        return *this;
    }

    // K_SERIALIZE_FIELDS를 적은 구조체를 적힌 순서대로 쓴다.
    template <typename T>
        requires requires(const T &value) { value.GetFields(); }
    KSerializer &operator<<(const T &value)
    {
        std::apply([this](const auto &...fields) { ((*this << fields), ...); }, value.GetFields());
        return *this;
    }

    KSerializer &operator<<(float value);
    KSerializer &operator<<(double value);
    KSerializer &operator<<(const KPacketHeader &header);
    KSerializer &operator<<(std::span<const std::uint8_t> bytes);
    // 글자만 복사한다. 길이와 '\0'은 쓰지 않는다.
    KSerializer &operator<<(std::string_view inText);

    [[nodiscard]] bool IsValid() const { return isValid; }

    [[nodiscard]] std::size_t GetSize() const { return offset; }

private:
    // 모든 타입을 함수 하나로 처리하려고 가장 큰 8바이트로 받는다. 실제로는 size 바이트만 쓴다.
    void Write(std::uint64_t value, std::size_t size);

    std::span<std::uint8_t> buffer;
    std::size_t offset = 0;
    bool isValid = true;
};
} // namespace KDrone
