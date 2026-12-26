// FUN_005eef70 -- 0x005EEF70 -- sound.cpp: the three-argument sibling of FUN_005eeee0: same walk over the descriptor list a1 (virtual slot 113 lookup, wildcard match 0x005B2020 against a2),
// but it returns 0 at once when the third argument is 0.
//
//   uint32_t __thiscall FUN_005eef70(void* this, void* a1, const char* a2, uint32_t a3);     // RET 12; ECX = this is read first (`mov esi,ecx`); `cmp [esp+0xc],1 ; jc` tests a3 == 0 (unsigned)
//
//   if (a3 == 0 || !a1 || !a2 || ![this+0x4A04]) return 0;
//   n = (int)[a1+8]; if (n <= 0) return 0;                       // signed (`jle`)
//   for (i = 0; ; ) {
//       tab = [a1+0x10]; if (!tab) return 0;
//       base = [this+0x4A04];                                    // re-read every iteration
//       list = tab + base;  e = [list + i*4]; if (!e) return 0;
//       obj = this.vf113(base + e);                              // call [vt+0x1C4], one stack argument; the result is only tested / used as a pointer
//       if (!obj) return 0;
//       if (0x005B2020(obj /*ECX*/, a2 /*EDX*/) == 0) return [list + i*4];      // register convention (ECX, EDX), plain RET; 0 = match; the returned entry is re-read
//       if (++i >= (int)[a1+8]) return 0;                        // signed `jl`, the count is re-read
//   }
//
// vtable slot 113 = 0x1C4 / 4 (receiver unknown slot 113, see FUN_005eeee0). No alignment filler inside this function. EAX is fully written on every path (0 or a loaded dword); the vcall
// result does not reach EAX. Verified in the function lab (tests/lab/FUN_005eef70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005eef70(void* self, void* /*edx*/, void* a1, const char* a2, uint32_t a3) {
    if (a3 == 0u) return 0u;
    if (a1 == nullptr) return 0u;
    if (a2 == nullptr) return 0u;
    if (h2::rd<uint32_t>(self, 0x4A04) == 0u) return 0u;
    if (static_cast<int32_t>(h2::rd<uint32_t>(a1, 0x8)) <= 0) return 0u;
    int32_t i = 0;
    for (;;) {
        const uint32_t tab = h2::rd<uint32_t>(a1, 0x10);
        if (tab == 0u) return 0u;
        const uint32_t base = h2::rd<uint32_t>(self, 0x4A04);
        const uint32_t list = tab + base;
        const uint32_t e = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(list)), static_cast<uintptr_t>(i) * 4u);
        if (e == 0u) return 0u;
        const uint32_t obj = h2::vcall<uint32_t>(self, 113, base + e);
        if (obj == 0u) return 0u;
        const uint32_t r = reinterpret_cast<uint32_t(__fastcall*)(uint32_t, const char*)>(h2::resolveCall(0x005B2020))(obj, a2);
        if (r == 0u) return h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(list)), static_cast<uintptr_t>(i) * 4u);
        ++i;
        if (!(i < static_cast<int32_t>(h2::rd<uint32_t>(a1, 0x8)))) return 0u;
    }
}

} // namespace h2::impl
