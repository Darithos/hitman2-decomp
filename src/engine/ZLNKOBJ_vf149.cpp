// ZLNKOBJ vtable slot 149 -- 0x0047FD90 -- release the three object references kept at this+0xF9, +0xFD and +0x101 (each one that is set: resolve it with the engine object
// at g_pSysInterface+0x98 and call that object's vf127(1); then clear the field).
//
//   uint32_t __thiscall ZLNKOBJ_vf149(ZLNKOBJ* this);          // plain RET; EAX = see below
//
// for off in (0xF9, 0xFD, 0x101):                              // three identical blocks, in this order (fields are unaligned dwords)
//     ref = this->off;                                         // read at the start of its own block
//     if (ref) {
//         engine = [0x006A8C64]->0x98;                         // g_pSysInterface is a global POINTER, re-read in every block
//         obj = 0x00424330(engine, ref);                       // GeomRefToPtr: __thiscall, 1 stack arg (RET 4); EAX = obj (0 or a pointer: a full write)
//         if (obj) { obj->vf127(1);                            // vtable +0x1FC, __thiscall, 1 stack arg; result kept in EAX
//                    this->off = 0; }
//     }
// EAX AT THE RET: that of the LAST block: 0 when its reference was 0 or GeomRefToPtr returned 0 (EAX was tested against 0), otherwise the result of obj->vf127(1) (the
// field store does not touch EAX). The results of the first two blocks are overwritten by the next block's `mov eax,[esi+off]`.
// Callee-EAX: vf127 (virtual, any class): tools/audit_callee_eax.py finds none of the 97 slot-127 targets leaky (each writes the whole EAX), 0x00424330 -> 0x00428470 writes the
// full EAX on every path (vf177). So plain calls give the original's EAX.
// Global read: 0x006A8C64 (pointer, read three times). Verified in the function lab (tests/lab/ZLNKOBJ_vf149.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// One block of the original: returns the EAX the block leaves behind.
uint32_t ZLNKOBJ_vf149_Block(void* self, uintptr_t off) {
    const uint32_t ref = h2::rd<uint32_t>(self, off);
    if (ref == 0) return 0u;
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const obj = h2::callThis<const void*>(0x00424330, engine, ref);
    if (obj == nullptr) return 0u;
    const uint32_t r = h2::vcall<uint32_t>(obj, 127, 1u);
    h2::wr<uint32_t>(self, off, 0u);
    return r;
}
} // namespace

uint32_t __fastcall ZLNKOBJ_vf149(void* self, void* /*edx*/) {
    ZLNKOBJ_vf149_Block(self, 0xF9);
    ZLNKOBJ_vf149_Block(self, 0xFD);
    return ZLNKOBJ_vf149_Block(self, 0x101);
}

} // namespace h2::impl
