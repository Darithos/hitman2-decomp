// ZParticleController vtable slot 82 -- 0x004468E0 -- size the controller's geometry from its vector: radius = |v| + [0x63B7E8], handed to the object at this+8; then register this in the
// helper object at g_pSysInterface+0x98 (GeomPtrToRef) and keep the reference there at +0x14.
//
//   uint32_t __thiscall ZParticleController_vf082(ZParticleController* this);            // plain RET; EAX = the result of 0x00424310 (also stored at helper+0x14)
//
// 0x00455290(this);                                              // __thiscall, no args, result unused (the callee can return without writing EAX: it is overwritten by the next instruction)
// r = this.vf9();                                                // vtable +0x24, no args; the result is used as a pointer (non-leaky targets)
// 0x005BCC30(r->8 /*ECX*/, &v);                                  // __thiscall, 1 stack arg, RET 4: writes the 3 floats v[0..2] (the original's frame is sub esp,0xC: 12 bytes)
// len = sqrt(v[2]*v[2] + v[1]*v[1] + v[0]*v[0]) + [0x0063B7E8];  // x87: FLD/FMUL/FADDP/FSQRT/FADD, in this order (precision control live); stored as a float with FSTP into the outgoing stack slot
// 0x005BBCC0(this->8 /*ECX, read now*/, len);                    // __thiscall, 1 stack arg (the float's bits), RET 4
// 0x005BBD20(this->8 /*ECX, read again*/, 1);                    // __thiscall, 1 stack arg, RET 4
// h = [0x006A8C64]->0x98;  e = 0x00424310(h, this);              // GeomPtrToRef, __thiscall, 1 stack arg; g_pSysInterface (global POINTER, used unchecked)
// h = [0x006A8C64]->0x98;  h->0x14 = e;                          // g_pSysInterface re-read
// return e;                                                       // EAX = e (0x00424310 writes all of EAX; audit: not leaky)
// Global read: 0x006A8C64 (pointer, twice). Verified in the function lab (tests/lab/ZParticleController_vf082.cpp), also at FNLAB_PC=24/53/64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZParticleController_vf082(void* self, void* /*edx*/) {
    alignas(4) uint8_t frame[0xC];                                 // sub esp,0xC: the vector filled by 0x005BCC30
    h2::callThis<uint32_t>(0x00455290, self);
    void* const r = h2::vcall<void*>(self, 9);
    h2::callThis<uint32_t>(0x005BCC30, h2::rdp(r, 8), static_cast<void*>(frame));
    const uint32_t kv = h2::g<uint32_t>(0x0063B7E8);               // .rdata constant (real value in the lab)
    uint32_t bits;
    uint8_t* const fp = frame;
    __asm {
        mov   eax, fp
        fld   dword ptr [eax + 8]
        fmul  dword ptr [eax + 8]
        fld   dword ptr [eax + 4]
        fmul  dword ptr [eax + 4]
        faddp st(1), st
        fld   dword ptr [eax]
        fmul  dword ptr [eax]
        faddp st(1), st
        fsqrt
        fadd  dword ptr [kv]
        fstp  dword ptr [bits]
    }
    h2::callThis<uint32_t>(0x005BBCC0, h2::rdp(self, 8), bits);
    h2::callThis<uint32_t>(0x005BBD20, h2::rdp(self, 8), 1u);
    const void* helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t e = h2::callThis<uint32_t>(0x00424310, helper, self);
    helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    h2::wr<uint32_t>(const_cast<void*>(helper), 0x14, e);
    return e;
}

} // namespace h2::impl
