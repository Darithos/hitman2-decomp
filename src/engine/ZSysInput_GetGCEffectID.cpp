// ZSysInput_GetGCEffectID -- 0x00410A90 -- sysinput.cpp: map an effect name to a GameCube effect id: wildcard-match (0x005B2020) the name against seven patterns held in .data
// (0x006835AC, A0, 94, 88, 78, 6C, 60) in that order and return 1..6 for the first six that match, 7 for the seventh, 0 when none matches.
//
//   uint32_t __stdcall ZSysInput_GetGCEffectID(uint32_t unused, const char* name);     // RET 8; no ECX read (ECX is overwritten before use); the first stack argument is never read
//
// EAX at every ret is a full constant: 1..6 (`mov eax,n`), or `neg eax ; sbb eax,eax ; and eax,-7 ; add eax,7` = 7 when the last match returned 0, else 0.
// Declared __fastcall with unread ECX / EDX (rule (n)). 0x005B2020 is entered with ECX = name, EDX = pattern, plain RET.
// Verified in the function lab (tests/lab/ZSysInput_GetGCEffectID.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// 0x005B2020: register convention, ECX = string, EDX = pattern, plain RET (no stack arguments), EAX = 0 for a match
inline uint32_t ZSysInput_GetGCEffectID_Match(const void* s, uint32_t pat) {
    return reinterpret_cast<uint32_t(__fastcall*)(const void*, uint32_t)>(h2::resolveCall(0x005B2020))(s, pat);
}
} // namespace

uint32_t __fastcall ZSysInput_GetGCEffectID(void* /*ecx*/, void* /*edx*/, uint32_t /*unused*/, const void* s) {
#define M ZSysInput_GetGCEffectID_Match
    if (M(s, 0x006835AC) == 0u) return 1u;
    if (M(s, 0x006835A0) == 0u) return 2u;
    if (M(s, 0x00683594) == 0u) return 3u;
    if (M(s, 0x00683588) == 0u) return 4u;
    if (M(s, 0x00683578) == 0u) return 5u;
    if (M(s, 0x0068356C) == 0u) return 6u;
    return M(s, 0x00683560) == 0u ? 7u : 0u;
#undef M
}

} // namespace h2::impl
