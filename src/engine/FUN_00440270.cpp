// FUN_00440270 -- 0x00440270 -- set the flag 0x10000 in this+0x30 and in the same field of every ancestor, walking up with vtable slot 9 (the "Parent" getter, ZGEOM_vf009).
//
//   uint32_t __thiscall FUN_00440270(void* this);     // plain RET, no stack argument (caller AttachGeom 0x004401EB: `mov ecx,edi ; call`)
//
//   while (this) { this->[0x30] |= 0x10000; this = this.vf9(); }       // vf9: __thiscall, no argument, plain RET
//
// EAX AT THE RET: a null `this` returns before any write, so EAX = the caller's EAX: `entryEax` (the hook stub copies it into EDX). Otherwise the loop ends when the last vf9 call returned
// 0 (`mov ecx,eax ; test ecx,ecx ; jnz`), so EAX = 0. The slot-9 target is ZGEOM_vf009 (0x0043EDE0, 114 vtables; it writes EAX on every path: `xor eax,eax` or the result of 0x005BDA20, which
// also writes EAX on both paths); the one other class with a different slot-9 body, ZWINOBJSPRITEHOLDER (0x005AE0D0, RET 4), is not a ZGEOM and cannot be reached from AttachGeom's chain. So a plain
// vcall is enough for the result (the value is only ever used as the next ECX).
// Order of the original per round: edx=[this+0x30], eax=[this] (vtable), or edx,0x10000, [this+0x30]=edx, call [eax+0x24].
// Verified in the function lab (tests/lab/FUN_00440270.cpp; EaxThunk + a chain of mock objects). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00440270(void* self, uint32_t entryEax) {
    void* cur = self;
    if (!cur) return entryEax;
    uint32_t eax = 0;
    while (cur) {
        const uint32_t flags = h2::rd<uint32_t>(cur, 0x30);
        h2::wr<uint32_t>(cur, 0x30, flags | 0x10000u);
        eax = h2::vcall<uint32_t>(cur, 9);
        cur = reinterpret_cast<void*>(static_cast<uintptr_t>(eax));
    }
    return eax;                                                      // 0
}

} // namespace h2::impl
