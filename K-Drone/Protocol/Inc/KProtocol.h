#pragma once

#include "KPacketUtils.h"

#include <cstdint>

namespace KDrone
{
// 연결 확인
// REQ: 살아 있는지 물어봄, ACK: 그 응답, NFY: 응답 없이 주기적으로 살아 있다고 알림
// Payload 없음
constexpr std::uint16_t K_REQ_HEART_BEAT = 0x0001;
constexpr std::uint16_t K_ACK_HEART_BEAT = MakeAck(K_REQ_HEART_BEAT);
constexpr std::uint16_t K_NFY_HEART_BEAT = MakeNotify(K_REQ_HEART_BEAT);

// 카메라 영상
// REQ: NFY를 만들기 위한 번호이며 아직 보내지 않음, NFY: JPEG 조각 전송
// Payload: [KFrameHeader 6 | JPEG 조각]
constexpr std::uint16_t K_REQ_SEND_FRAME = 0x0002;
constexpr std::uint16_t K_NFY_SEND_FRAME = MakeNotify(K_REQ_SEND_FRAME);

// 콘솔 커맨드
// REQ: 커맨드 한 줄(예: "ctrl disarm"), ACK: 실행하면서 나온 콘솔 출력. 길면 여러 패킷으로 나눠 보냄
// Payload: '\0' 없는 문자열, 길이는 payloadSize
constexpr std::uint16_t K_REQ_COMMAND = 0x0003;
constexpr std::uint16_t K_ACK_COMMAND = MakeAck(K_REQ_COMMAND);
} // namespace KDrone
