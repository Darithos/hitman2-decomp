// ZLNKOBJ vtable slot 148 -- 0x0047FCB0 -- release ONE of the three object references kept at this+0xF9, +0xFD and +0x101, chosen by bits 0x20 / 0x10 of the second argument.
//
//   uint32_t __thiscall ZLNKOBJ_vf148(ZLNKOBJ* this, uint32_t a1, uint32_t flags);       // RET 8; a1 is not used; only the low byte of `flags` is read; EAX = see below
//
// r0 = this->0xF9;
// if (r0 == 0 && this->0xFD == 0 && this->0x101 == 0) return 0;                  // nothing to release (EAX = r0 = 0)
// if (flags & 0x20)      { ref = r0 (the value read at the top, NOT re-read);  off = 0xF9;  }
// else if (flags & 0x10) { ref = this->0xFD (re-read);                         off = 0xFD; }
// else                   { ref = this->0x101 (re-read);                        off = 0x101; }
// if (ref == 0) return 0;
// engine = [0x006A8C64]->0x98;                                                    // g_pSysInterface is a global POINTER (unchecked)
// obj = 0x00424330(engine, ref);                                                  // GeomRefToPtr: __thiscall, 1 stack arg (RET 4); a full write of EAX
// if (obj == 0) return 0;
// r = obj->vf127(1);  this->off = 0;  return r;                                   // vtable +0x1FC, __thiscall, 1 stack arg (RET 4)
// EAX AT THE RET: 0 on every early exit (the value that was tested against 0 is still in EAX), else the result of obj->vf127(1) (the field store does not touch EAX).
// Callee-EAX: vf127 (virtual, any class): tools/audit_callee_eax.py finds none of the 97 slot-127 targets leaky; 0x00424330 -> 0x00428470 writes the full EAX on every path (vf177).
// Global read: 0x006A8C64 (pointer, read once per call). Verified in the function lab (tests/lab/ZLNKOBJ_vf148.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t ZLNKOBJ_vf148_Release(void* self, uintptr_t off, uint32_t ref) {
    if (ref == 0) return 0u;
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const obj = h2::callThis<const void*>(0x00424330, engine, ref);
    if (obj == nullptr) return 0u;
    const uint32_t r = h2::vcall<uint32_t>(obj, 127, 1u);
    h2::wr<uint32_t>(self, off, 0u);
    return r;
}
} // namespace

uint32_t __fastcall ZLNKOBJ_vf148(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t flags) {
    const uint32_t r0 = h2::rd<uint32_t>(self, 0xF9);
    if (r0 == 0 && h2::rd<uint32_t>(self, 0xFD) == 0 && h2::rd<uint32_t>(self, 0x101) == 0) return 0u;
    const uint8_t cl = static_cast<uint8_t>(flags);
    if (cl & 0x20) return ZLNKOBJ_vf148_Release(self, 0xF9, r0);
    if (cl & 0x10) return ZLNKOBJ_vf148_Release(self, 0xFD, h2::rd<uint32_t>(self, 0xFD));
    return ZLNKOBJ_vf148_Release(self, 0x101, h2::rd<uint32_t>(self, 0x101));
}

} // namespace h2::impl
