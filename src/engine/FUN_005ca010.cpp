// FUN_005ca010 -- 0x005CA010 -- (zanimfile.cpp) test whether the table entry `arg->[0x44]` of a chunk matches `arg - this[3]`.
//
//   uint32_t __thiscall FUN_005ca010(void* this, void* arg);          // RET 4 (no direct caller read; vtable / indirect use)
//
//   p = this[1] ; flags = p[1] ; if (flags < 0 (signed)) { e = (flags & 0x40000000) ? p + p[4]*4 + 0x14 : p + 0x10 } else e = 0 ;
//   (e == 0 dereferences page 0 in the original: it faults there; reproduced with a volatile read)
//   i = arg[0x11] ; if (i >= e[0]) return AL = 0 with EAX = e[0] & 0xFFFFFF00 ;
//   m = e[1] & 0xC0000000 ; base = (m is 0x40000000 / 0x80000000 / 0xC0000000) ? e + e[2] : e + 8 ;
//   AL = (base[i] == (uint32_t)arg - this[3]) ; EAX upper 24 bits = base (the pointer left by LEA / ADD).
// EAX AT THE RET: all of EAX is defined on every path (path 1: [e] with AL cleared; paths 2/3: the base pointer with AL = 0/1): no entryEax.
// Verified in tests/lab/FUN_005ca010.cpp (cov_waiver: the e == 0 path, `xor edx,edx` at +0x20, faults on the next instruction in the original: page 0).
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ca010(void* self, void* /*edx*/, uint32_t arg) {
    const uint32_t p = h2::rd<uint32_t>(self, 4);
    const uint32_t flags = h2::rd<uint32_t>(reinterpret_cast<const void*>(p), 4);
    uint32_t e;
    if (static_cast<int32_t>(flags) < 0) {
        if (flags & 0x40000000u) e = p + h2::rd<uint32_t>(reinterpret_cast<const void*>(p), 0x10) * 4 + 0x14;
        else e = p + 0x10;
    } else {
        e = 0;
    }
    const uint32_t bound = *reinterpret_cast<const volatile uint32_t*>(static_cast<uintptr_t>(e));
    const uint32_t idx = h2::rd<uint32_t>(reinterpret_cast<const void*>(arg), 0x44);
    if (idx >= bound) return bound & 0xFFFFFF00u;
    const uint32_t m = h2::rd<uint32_t>(reinterpret_cast<const void*>(e), 4) & 0xC0000000u;
    uint32_t base;
    if (m == 0x40000000u || m == 0x80000000u || m == 0xC0000000u) base = h2::rd<uint32_t>(reinterpret_cast<const void*>(e), 8) + e;
    else base = e + 8;
    const uint32_t v = h2::rd<uint32_t>(reinterpret_cast<const void*>(base), idx * 4);
    const uint32_t al = (v == arg - h2::rd<uint32_t>(self, 0xc)) ? 1u : 0u;
    return (base & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
