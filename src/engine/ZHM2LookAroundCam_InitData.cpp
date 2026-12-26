// ZHM2LookAroundCam_InitData -- 0x004EE760 -- default values of the look-around camera (this+0x1B4..0x1E0 = four float triples) and two calls on the object kept at g_pSysInterface+0x1704.
//
//   uint32_t __thiscall ZHM2LookAroundCam_InitData(ZHM2LookAroundCam* this);   // plain RET, no stack argument; EAX = the result of the LAST virtual call (slot 27), see below
//
// this->0x1B4 = 0x42820000 (65.0f); 0x1B8 = 0; 0x1BC = 0; 0x1C0 = 0x42A00000 (80.0f); 0x1C4 = 0; 0x1C8 = 0; 0x1CC = 0; 0x1D0 = 0xC28C0000; 0x1D4 = 0; 0x1D8 = 0; 0x1DC = 0xC2C80000; 0x1E0 = 0;
// o = [g_pSysInterface + 0x1704];  o->vf3(&0x006AEE70 /*address of a global*/, 0x0068C0FC /*rdata string*/, 0);          // push 0 ; push 0x68C0FC ; push 0x6AEE70 ; call [edx+0xC]  (pops 3 args)
// o = [g_pSysInterface + 0x1704];  return o->vf27(0x0068C0FC);                                                           // push 0x68C0FC ; call [edx+0x6C] (pops 1)
//
// Slots are read from the receiver's own vtable (the object stored at sys+0x1704, a system sub-object of unknown class: `receiver unknown slot 3 / 27`); the pushes of each call are all popped by
// that call (no leftover push), and both slots are driven with their one pop shape.
// EAX AT THE RET: the result of the slot-27 call, and its EAX at entry is the VALUE of g_pSysInterface (`mov eax,[0x006A8C64]` right before) -- unknown whether every class's slot 27 writes EAX,
// so the call goes through a naked preload thunk (ECX = o, EAX = sys, 1 stack argument); the lab mock of slot 27 is a naked pass-through.
// Globals read: g_pSysInterface 0x006A8C64 twice (pointer, unchecked; re-read before the second call as in the original). Address-of: 0x006AEE70 (passed, not accessed).
// Verified in the function lab (tests/lab/ZHM2LookAroundCam_InitData.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov eax, eaxIn ; mov edx,[ecx] ; push arg ; call [edx+0x6C]   (slot 27, one stack argument popped by the callee)
__declspec(naked) uint32_t __stdcall ZHM2LookAroundCam_InitData_VCallEax27(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 6Ch]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZHM2LookAroundCam_InitData(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x1B4, 0x42820000u);
    h2::wr<uint32_t>(self, 0x1B8, 0u);
    h2::wr<uint32_t>(self, 0x1BC, 0u);
    h2::wr<uint32_t>(self, 0x1C0, 0x42A00000u);
    h2::wr<uint32_t>(self, 0x1C4, 0u);
    h2::wr<uint32_t>(self, 0x1C8, 0u);
    h2::wr<uint32_t>(self, 0x1CC, 0u);
    h2::wr<uint32_t>(self, 0x1D0, 0xC28C0000u);
    h2::wr<uint32_t>(self, 0x1D4, 0u);
    h2::wr<uint32_t>(self, 0x1D8, 0u);
    h2::wr<uint32_t>(self, 0x1DC, 0xC2C80000u);
    h2::wr<uint32_t>(self, 0x1E0, 0u);
    const void* const o1 = h2::rdp(h2::gp(0x006A8C64), 0x1704);
    h2::vcall<uint32_t>(o1, 3, reinterpret_cast<uint32_t>(h2::gaddr(0x006AEE70)), 0x0068C0FCu, 0u);       // vtable slot 3 = [edx+0xC]
    const uint32_t sys = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gp(0x006A8C64)));
    const void* const o2 = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(sys)), 0x1704);
    return ZHM2LookAroundCam_InitData_VCallEax27(const_cast<void*>(o2), sys, 0x0068C0FCu);               // vtable slot 27 = [edx+0x6C]
}

} // namespace h2::impl
