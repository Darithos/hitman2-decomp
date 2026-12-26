// ZMovementGuide_ClassInit2 -- 0x00459730 -- (vtable slot 0 of the ZMovementGuide vtable 0x00646758) ask the object at g_pSysInterface->0x98->0xAD8 (virtual slot 144) for the
// resource named by the string at 0x00686074 and keep the answer at this+0x454.
//
//   uint32_t __thiscall ZMovementGuide_ClassInit2(void* this);     // plain RET, no stack argument; EAX = the result of the virtual call (the same value that is stored)
//
//   sys = [0x006A8C64];                                // g_pSysInterface (global POINTER, used unchecked)
//   obj = sys->0x98->0xAD8;                            // two plain loads, `mov ecx,[eax+0x98] ; mov ecx,[ecx+0xAD8]`
//   r   = obj.vf144(0x00686074, 0);                    // call [vt+0x240]: TWO stack arguments (nothing cleans them up in the caller, so the target ends in RET 8); 0x686074 is pushed last = first argument
//   [this+0x454] = r;  return r;
//
// Callee-EAX: the virtual call's result reaches EAX, and the receiver is a loaded pointer (any class), so the call goes through a naked thunk that enters the callee with the
// original's EAX = the g_pSysInterface pointer (`mov eax,[0x6A8C64]` is the last write to EAX before the call; EDX = the vtable pointer), the lab mock is a naked pass-through.
// Global read: 0x006A8C64 (pointer). Address-of: 0x00686074 is an immediate .rdata pointer (a string), passed as is.
// Verified in the function lab (tests/lab/ZMovementGuide_ClassInit2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov edx,[ecx] ; push 0 ; push 0x686074 ; call [edx+0x240]   (ECX = the object, EAX = eaxIn at the call, the callee pops both arguments)
__declspec(naked) uint32_t __stdcall ClassInit2_Call240(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0
        push 686074h
        call dword ptr [edx + 240h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZMovementGuide_ClassInit2(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* const engine = h2::rdp(sys, 0x98);
    void* const obj = h2::rdp(engine, 0xAD8);
    const uint32_t r = ClassInit2_Call240(obj, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys)));
    h2::wr<uint32_t>(self, 0x454, r);
    return r;
}

} // namespace h2::impl
