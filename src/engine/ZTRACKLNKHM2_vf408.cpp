// ZTRACKLNKHM2 vtable slot 408 -- 0x0050AF00 -- "enter" the track: when no handle is stored yet (this->0x7A9 == 0), make one (vf203 / vf135 depending on a float from the system interface), then
// refresh (0x0050A990) and register the string-id entry through vf70.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf408(ZTRACKLNKHM2* this);            // RET (no stack args); EAX = see below
//
// if (this->0x7A9 != 0) return this->0x7A9;                                     // EAX = the non-zero field value
// if (this.vf203(1, 1, 0) /* AL */ == 0) {                                       // vtable +0x32C, 3 stack args (RET 0xC); only AL is tested
//     sys = [0x006A8C64];                                                        // g_pSysInterface (global POINTER, used unchecked), read here ...
//     f = sys.vf73(0x0068E0BC, 0x3A4);                                           // vtable +0x124, 2 stack args, float result in ST0
//     edi = (f > [0x0063B864]) ? this->0x797 : this->0x79B;                      // fcomp ; test ah,0x41 ; jnz: less / equal / unordered take 0x79B (the field is read BEFORE the next call)
//     this.vf131();                                                              // vtable +0x20C, no args, result unused
//     this->0x7A9 = this.vf135(edi, 1);                                          // vtable +0x21C, 2 stack args (RET 8); the full EAX is stored
// }
// 0x0050A990(this /*ECX*/);                                                      // __thiscall, no args, result unused
// vt = this->vtable;                                                             // read BEFORE the next call
// eng = ([0x006A8C64] /* ... and read again here */)->0x98;
// r = 0x004206E0(eng /*ECX*/, 0x006893A0, 0, 0x0068E0BC, 0x3B1);                // __thiscall, 4 stack args (RET 0x10)
// return vt[70](this /*ECX*/, r, 0, 0);                                          // vtable +0x118 of the vtable read earlier, 3 stack args; EAX = that result
//
// EAX AT THE RET: the field value (non-zero), or the result of the vf70 call. Callee-EAX: slot 70 of this class is 0x0043E4A0, which ends in `call [edx+0x10c] ; ret 0xC` and writes the full EAX
// (tools/audit_callee_eax.py: no leaky target in this class); 0x0047F050 (slot 135, result stored) likewise. The float compare runs on the live FPU in a naked thunk (ST0 is the callee's
// result, compared with the .rdata constant at full x87 precision). Global read: 0x006A8C64 (pointer, read twice on the main path). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf408.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; two stack args (a, b) ; fn returns a float in ST0 ; fcomp [0x0063B864] ; returns the x87 status word
__declspec(naked) uint32_t __stdcall Vf408_CallFcomp(uintptr_t fn, uint32_t ecxv, uint32_t a, uint32_t b) {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        mov  ecx, [esp + 16]
        call dword ptr [esp + 12]
        fcomp dword ptr ds:[0x0063B864]
        fnstsw ax
        movzx eax, ax
        ret  16
    }
}
inline uint32_t Vf408_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf408(void* self, void* /*edx*/) {
    const uint32_t cur = h2::rd<uint32_t>(self, 0x7A9);
    if (cur != 0) return cur;
    if (h2::vcall<uint8_t>(self, 203, 1u, 1u, 0u) == 0) {
        void* const sys = h2::gp(0x006A8C64);
        const uint32_t vt = h2::rd<uint32_t>(sys, 0);                                   // mov edx,[ecx]
        const uint32_t sw = Vf408_CallFcomp(Vf408_Slot(vt, 73), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys)),
                                            static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068E0BC))), 0x3A4u);
        const uint32_t edi = (sw & 0x4100u) ? h2::rd<uint32_t>(self, 0x79B) : h2::rd<uint32_t>(self, 0x797);
        h2::vcall<uint32_t>(self, 131);
        h2::wr<uint32_t>(self, 0x7A9, h2::vcall<uint32_t>(self, 135, edi, 1u));
    }
    h2::callThis<uint32_t>(0x0050A990, self);
    const uint32_t vtSelf = h2::rd<uint32_t>(self, 0);                                  // mov edi,[esi]
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, eng, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006893A0))), 0u,
                                              static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068E0BC))), 0x3B1u);
    return reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(Vf408_Slot(vtSelf, 70))(self, r, 0u, 0u);
}

} // namespace h2::impl
