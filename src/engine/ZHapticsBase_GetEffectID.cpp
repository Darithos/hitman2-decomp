// ZHapticsBase_GetEffectID -- 0x00410DA0 -- sysinputhaptics.cpp: map an effect name to an effect id: wildcard-match (0x005B2020) the name against six patterns held in .data
// (0x006835AC, A0, 94, 88, 6C, 60) in that order and return 1..5 for the first five that match, 6 for the sixth, 0 when none matches.
//
//   uint32_t __stdcall ZHapticsBase_GetEffectID(const char* name);                      // RET 4; no ECX read (ECX is overwritten before use)
//
// EAX at every ret is a full constant: 1..5, or `neg eax ; sbb eax,eax ; and eax,-6 ; add eax,6` = 6 when the last match returned 0, else 0.
// Declared __fastcall with unread ECX / EDX (rule (n)). 0x005B2020 is entered with ECX = name, EDX = pattern, plain RET.
// Verified in the function lab (tests/lab/ZHapticsBase_GetEffectID.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// 0x005B2020: register convention, ECX = string, EDX = pattern, plain RET (no stack arguments), EAX = 0 for a match
inline uint32_t ZHapticsBase_GetEffectID_Match(const void* s, uint32_t pat) {
    return reinterpret_cast<uint32_t(__fastcall*)(const void*, uint32_t)>(h2::resolveCall(0x005B2020))(s, pat);
}
} // namespace

uint32_t __fastcall ZHapticsBase_GetEffectID(void* /*ecx*/, void* /*edx*/, const void* s) {
#define M ZHapticsBase_GetEffectID_Match
    if (M(s, 0x006835AC) == 0u) return 1u;
    if (M(s, 0x006835A0) == 0u) return 2u;
    if (M(s, 0x00683594) == 0u) return 3u;
    if (M(s, 0x00683588) == 0u) return 4u;
    if (M(s, 0x0068356C) == 0u) return 5u;
    return M(s, 0x00683560) == 0u ? 6u : 0u;
#undef M
}

} // namespace h2::impl
