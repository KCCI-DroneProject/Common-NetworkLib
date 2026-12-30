#pragma once

#include "KPacketUtils.h"

namespace KDrone
{
constexpr std::uint16_t K_REQ_HEART_BEAT = 0x0001;
constexpr std::uint16_t K_ACK_HEART_BEAT = MakeAck(K_REQ_HEART_BEAT);
constexpr std::uint16_t K_NFY_HEART_BEAT = MakeNotify(K_REQ_HEART_BEAT);

constexpr std::uint16_t K_REQ_SEND_FRAME = 0x0002;
constexpr std::uint16_t K_NFY_SEND_FRAME = MakeNotify(K_REQ_SEND_FRAME);
} // namespace KDrone
