// ZOMNILIGHT vtable slot 55 -- 0x00443660 -- (only when bit 0 of this->0x14 is set) draw/transform through the target object a1: slot 115, then fetch a block of geometry data from the mask object at
// g_pSysInterface->0x18A0->0x18 (slot 22), fill a 3-float vector with one of its floats, run slots 117 and 116 of a1 with it.
//
//   uint32_t __thiscall ZOMNILIGHT_vf055(ZOMNILIGHT* this, IRenderer* a1, uint32_t a2, uint32_t a3, uint32_t a4);       // RET 0x10 (4 stack args); EAX = see below
//
// fl = this->0x14;
// if ((fl & 1) == 0) return fl;                                  // EAX = fl (`mov eax,[ebp+0x14]`, the full dword)
// a1.vf115(a3, a4, a2, (fl >> 3) & 0xFFFFFF01);                  // vtable +0x1CC, 4 stack args (a3 is the first; the last one pushed first = the flag word)
// Y = [0x006A8C64]->0x18A0->0x18;                                // g_pSysInterface (global POINTER, used unchecked) -> an object -> a member object Y (read once here)
// Y.vf22(this->0x8->0x68, F + 0xC);                              // vtable +0x58, 2 stack args; F = the original's 0x38-byte frame, F+0xC .. F+0x37 is the buffer the callee may fill
// v = *(uint32_t*)(F + 0x30);                                    // read from the frame (the buffer's tail / stack garbage: a callee written value in the lab)
// F[4] = v;  F[0] = v;  F[8] = v;                                // three dwords at F+4, F+0, F+8 (in this order)
// a1.vf117(a3, a4, F);                                           // vtable +0x1D4, 3 stack args (a3 first, a4, &F)
// F[0] = F[4] = F[8] = (float)*(float*)(F + 0x2C);               // three FLD m32 / FSTP m32 round trips of the float at F+0x2C (a signalling NaN comes out quieted), stored at F+0, F+4, F+8
// return a1.vf116(a3, a4, F);                                    // vtable +0x1D0, 3 stack args; EAX = the result
// LOCALS (R2): the original reserves `sub esp,0x38`; F = the whole 0x38-byte frame (F+0xC.. is the buffer slot 22 may fill, F+0.. the one slots 117 / 116 receive); offsets 0x2C and 0x30 are read back.
// Callee-EAX: EAX is a1.vf116's result. a1 is a loaded argument (any class); at the call the original's EAX = &F (a stack address), so a slot-116 method that returned without writing EAX would hand a
// stack address back; the audit finds both known slot-116 targets (0x004414D0 / 0x0043E8B0) full-EAX writers, so a plain call is exact. The slot-115 / 117 / 22 results are ignored.
// x87: the float copies are executed with FLD/FSTP in a tiny naked helper (quieting of signalling NaNs and the sticky exception flags like the game).
// Global read: 0x006A8C64 (pointer, read once on the path with bit 0 set). Verified in the function lab (tests/lab/ZOMNILIGHT_vf055.cpp), also at FNLAB_PC=24/53/64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// float copy as the original does it: FLD m32 ; FSTP m32 (a signalling NaN comes out quieted; the FPU's sticky invalid / denormal flags are raised like in the original)
__declspec(naked) uint32_t __stdcall ZOMNILIGHT_vf055_FldFst(uint32_t bits) {
    __asm {
        fld   dword ptr [esp + 4]
        fstp  dword ptr [esp + 4]
        mov   eax, [esp + 4]
        ret   4
    }
}
} // namespace

uint32_t __fastcall ZOMNILIGHT_vf055(void* self, void* /*edx*/, void* a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    const uint32_t fl = h2::rd<uint32_t>(self, 0x14);
    if ((fl & 1u) == 0u) return fl;
    alignas(4) uint8_t F[0x38];
    h2::vcall<uint32_t>(a1, 115, a3, a4, a2, (fl >> 3) & 0xFFFFFF01u);
    void* const y = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
    const uint32_t key = h2::rd<uint32_t>(h2::rdp(self, 0x8), 0x68);
    h2::vcall<uint32_t>(y, 22, key, static_cast<void*>(F + 0xC));
    const uint32_t v = h2::rd<uint32_t>(F, 0x30);
    h2::wr<uint32_t>(F, 4, v);
    h2::wr<uint32_t>(F, 0, v);
    h2::wr<uint32_t>(F, 8, v);
    h2::vcall<uint32_t>(a1, 117, a3, a4, static_cast<void*>(F));
    h2::wr<uint32_t>(F, 0, ZOMNILIGHT_vf055_FldFst(h2::rd<uint32_t>(F, 0x2C)));
    h2::wr<uint32_t>(F, 4, ZOMNILIGHT_vf055_FldFst(h2::rd<uint32_t>(F, 0x2C)));
    h2::wr<uint32_t>(F, 8, ZOMNILIGHT_vf055_FldFst(h2::rd<uint32_t>(F, 0x2C)));
    return h2::vcall<uint32_t>(a1, 116, a3, a4, static_cast<void*>(F));
}

} // namespace h2::impl
