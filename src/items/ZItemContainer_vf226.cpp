// ZItemContainer vtable slot 226 -- 0x00479950 -- dispatch on bit 10 of a flag word reached through the container's +0x6E pointer.
//
//   uint32_t __thiscall ZItemContainer_vf226(ZItemContainer* this, uint32_t arg1 /*unused*/, uint32_t arg2);   // RET 8; EAX = the result of the last virtual call made
//
//   p = *(void**)(this + 0x6E);                 // unaligned pointer field
//   if ((((uint32_t*)(((void**)p)[2]))[0x3C/4] >> 10 & 1) == 0)   // flags = *(uint32_t*)([p+8] + 0x3C); bit 10 clear
//       return this->vf19();                                       // vtable slot 0x4C/4 = 19, no args
//   0x00479820(this, arg2);                                        // thiscall, result ignored (overwritten below)
//   o = p'->vf9();                                                 // p' = *(this+0x6E) RE-READ; vtable slot 0x24/4 = 9, no args
//   if ((uint8_t)o->vf115(0x1007D3) != 0) {                        // vtable slot 0x1CC/4 = 115, only AL is tested
//       o2 = (*(this+0x6E) re-read)->vf9();
//       return o2->vf176(*(this+0x6E) re-read, *(this+0x7C) re-read);  // slot 0x2C0/4 = 176; pushed order: first arg = [this+0x6E], second = [this+0x7C]
//   }
//   return this->vf19();
//
// EAX at every RET is the result of a virtual call (the vf19 call or the vf176 call); the 0x00479820 / vf9 / vf115 results never reach EAX.
// The first stack argument is not read by the original.
//
// CALLEE-LEAK FIX (HOOKED in the played set): vf176 (RET 8) can return WITHOUT writing EAX (a bare `ret 8`, or only AL written), which hands back the EAX it was called with, and that
// value is then this function's result. In the original the EAX at the vf176 call (0x004799AC) is `o2`, the object the second vf9 call returned (`mov ecx,eax ; call [edx+0x2C0]`; the
// result of that call is the receiver and `this` at once). A plain C++ vcall returns whatever EAX the compiler held, so the call goes through a naked thunk
// (ZItemContainer_vf226_CallThisEax2) that loads ECX = EAX = o2 and the two stack arguments like the original; the vtable slot is read right before the call.
// The slot-19 calls (self's own vtable: only 0x0043BEA0 in the ZItemContainer class, which writes EAX) are audit-clean and stay plain.
//
// Verified in the function lab (tests/lab/ZItemContainer_vf226.cpp), full EAX compared; the slot-176 mock is a naked EAX pass-through that sometimes returns without writing EAX
// or writes only AL. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- an original __thiscall method with TWO stack arguments (RET 8) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZItemContainer_vf226_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZItemContainer_vf226(void* self, void* /*edx*/, uint32_t /*arg1*/, uint32_t arg2) {
    const void* flagsOwner = rdp(rdp(self, 0x6E), 0x8);
    if (((rd<uint32_t>(flagsOwner, 0x3C) >> 10) & 1u) == 0) return h2::vcall<uint32_t>(self, 0x4C / 4);

    h2::callThis<uint32_t>(0x00479820, self, arg2);

    void* o = h2::vcall<void*>(rdp(self, 0x6E), 0x24 / 4);
    if ((h2::vcall<uint32_t>(o, 0x1CC / 4, 0x001007D3u) & 0xFFu) == 0) return h2::vcall<uint32_t>(self, 0x4C / 4);

    void* o2 = h2::vcall<void*>(rdp(self, 0x6E), 0x24 / 4);
    const uint32_t f7c = rd<uint32_t>(self, 0x7C);
    const uint32_t f6e = rd<uint32_t>(self, 0x6E);
    return ZItemContainer_vf226_CallThisEax2(rd<uint32_t>(rdp(o2, 0), 0x2C0u), u32(o2), u32(o2), f6e, f7c);     // EAX at the call = o2
}

} // namespace h2::impl
