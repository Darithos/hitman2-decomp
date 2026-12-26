// FUN_005ee7b0 -- 0x005EE7B0 -- vtable method (slot 121; data refs 0x00661604, 0x006619F4): reset two embedded list objects and two fields.
//
//   uint32_t __thiscall FUN_005ee7b0(void* this);       // plain RET, no stack argument; EAX = the result of the second virtual call (nothing writes EAX afterwards)
//
//   vt1 = [this+0x4AB4];                                // the embedded object at this+0x4AB4 has its vtable pointer in its first dword
//   [this+0x48AF] = 0;                                  // dword, unaligned
//   r1 = obj(this+0x4AB4).vf3();                        // call [vt1+0xC], ECX = this+0x4AB4, no stack argument; EAX = vt1 at the call
//   r2 = obj(this+0x4A08).vf3();                        // vtable re-read ([this+0x4A08]) after the first call; EAX = r1 at the call
//   [this+0x4876] = 0;                                  // byte
//   return r2;
//
// Callee-EAX (R1): both calls are virtual calls on embedded objects (class vtable 0x0063B438, slot 3 = 0x005ADF70, which returns whatever EAX it was entered with after its
// cleanup loop; a derived class may override it), and the result reaches our EAX: both go through a naked preload thunk that enters the slot with the original's EAX (vt1 for the
// first call, r1 for the second). Slot 3 of that class has no stack argument (plain RET).
// Verified in the function lab (tests/lab/FUN_005ee7b0.cpp: naked EAX pass-through mocks that log their entry EAX). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+0xC]      (no stack argument for the slot)
__declspec(naked) uint32_t __stdcall FUN_005ee7b0_Call3(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005ee7b0(void* self, void* /*edx*/) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    const uint32_t vt1 = h2::rd<uint32_t>(self, 0x4AB4);
    h2::wr<uint32_t>(self, 0x48AF, 0u);
    const uint32_t r1 = FUN_005ee7b0_Call3(base + 0x4AB4, vt1);
    const uint32_t r2 = FUN_005ee7b0_Call3(base + 0x4A08, r1);
    h2::wr<uint8_t>(self, 0x4876, 0u);
    return r2;
}

} // namespace h2::impl
