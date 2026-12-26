// FUN_005eeee0 -- 0x005EEEE0 -- sound.cpp: walk the entries of a descriptor list (a1) and return the first stored entry value whose sound-object lookup (virtual slot 113 of `this`) is NOT matched
// by the wildcard name matcher 0x005B2020 against the name string a2; 0 when an argument is null, the engine block is missing, or the walk ends / a lookup fails.
//
//   uint32_t __thiscall FUN_005eeee0(void* this, void* a1, const char* a2);     // RET 8; ECX = this is read first (`mov esi,ecx`)
//
//   if (!a1 || !a2 || ![this+0x4A04]) return 0;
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
// vtable slot 113 = 0x1C4 / 4 (receiver unknown slot 113: the vtable of the sound class is not in data/vtables_raw.json; one stack argument pushed, the pop count of the real target was not
// read). pad 005EEEE0@005EEF09 (7 bytes `lea esp,[esp]`, loop alignment filler: executed by the original, skipped here).
// EAX is fully written on every path (0 or a loaded dword). The vcall result does not reach EAX (it is only tested and passed as ECX), so a plain vcall is enough.
// Verified in the function lab (tests/lab/FUN_005eeee0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005eeee0(void* self, void* /*edx*/, void* a1, const char* a2) {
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
