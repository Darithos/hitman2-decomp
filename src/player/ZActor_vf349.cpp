// ZActor::vf349 -- 0x00469E60 -- map a name string to a small index: two fixed names give 1 / 2, a pattern match gives 0, else a number parsed after a fixed prefix plus 3.
//
//   uint32_t __thiscall ZActor_vf349(void* this /*unused*/, const char* s);   // RET 4
//
// if (_strcmpi(s, (char*)0x006867C0) == 0) return 1;           // 0x619070, __cdecl (s, other), result tested for zero
// if (_strcmpi(s, (char*)0x00686070) == 0) return 2;
// if (0x005B2020(ecx = s, edx = (char*)0x006867B8) != 0) return 0;     // register call: ECX = string, EDX = pattern, plain RET; EAX tested
// n = strlen((char*)0x006867B0) (a constant string in the image, scanned with repne scasb);
// return atoi_like(s + n) + 3;                                 // 0x005A1371, __cdecl, 1 stack argument, result + 3
//
// EAX at the ret: 1, 2, 0 or (callee result + 3): every path writes the full EAX. `this` is never used.
// Verified in the function lab (tests/lab/ZActor_vf349.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZActor_vf349(void* /*self*/, void* /*edx*/, const char* s) {
    const uint32_t sp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s));
    if (h2::callCdecl<uint32_t>(0x00619070, sp, 0x006867C0u) == 0) return 1u;
    if (h2::callCdecl<uint32_t>(0x00619070, sp, 0x00686070u) == 0) return 2u;
    const uint32_t m = reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(h2::resolveCall(0x005B2020))(sp, 0x006867B8u);
    if (m != 0) return 0u;
    const uint8_t* pre = static_cast<const uint8_t*>(h2::gaddr(0x006867B0));
    uint32_t n = 0;
    while (pre[n] != 0) ++n;
    const uint32_t r = h2::callCdecl<uint32_t>(0x005A1371, sp + n);
    return r + 3u;
}

} // namespace h2::impl
