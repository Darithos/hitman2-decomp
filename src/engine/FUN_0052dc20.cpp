// FUN_0052dc20 -- 0x0052DC20 -- look an object up through the engine's helper object and store the converted reference at this+0x80.
//
//   uint32_t __thiscall FUN_0052dc20(void* this, uint32_t a1, uint32_t a2);   // RET 8 (the two stack arguments are never read); EAX = the result of 0x00424310 in full
//
//   sys = [0x006A8C64]                                            // g_pSysInterface, a pointer global, used unchecked
//   o   = [[sys+0x98]+0xAD8]                                      // two loads; o is an object with a vtable
//   r   = o->vf144(0x006864E0, 0)                                 // call [vt+0x240], TWO stack arguments (first C argument 0x006864E0, then 0), ECX = o; EAX at the call = sys (see below)
//   sys = [0x006A8C64]                                            // the global is RE-READ after the call
//   x   = 0x00424310([sys+0x98] /*ECX*/, r)                       // __thiscall, ONE stack argument (RET 4 via its tail jump to 0x004283E0): GeomPtrToRef
//   [this+0x80] = x
//   return x
//
// EAX AT THE RET: the result of 0x00424310. Callee-EAX rule: 0x00424310 is `mov ecx,[ecx+4] ; jmp 0x004283E0`, and 0x004283E0 / 0x00428370 write EAX on every path (0 or the converted value), so a
// plain call keeps the result. The VIRTUAL call's result r is passed on as an argument, and its callee is whatever class o is: a slot may return without writing EAX, in which case r is the
// EAX the original had at the call (`mov eax,[0x6A8C64]` = sys, never changed by the two loads). So the vcall goes through a naked preload thunk that loads ECX, EAX = sys, EDX = vtable and
// pushes the two arguments like the original.
// No direct caller (vtable slot only): convention from the asm (`mov esi,ecx`, nothing read from the stack, `ret 8`).
// Global read: 0x006A8C64 (pointer, twice). Verified in the function lab (tests/lab/FUN_0052dc20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](o) ; mov eax,[esp+8](eaxIn) ; mov edx,[ecx] ; push b ; push a ; call [edx+0x240]     (EAX = sys at the call, as in the original)
__declspec(naked) uint32_t __stdcall FUN_0052dc20_Call240(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x240]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_0052dc20(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* const obj = h2::rdp(h2::rdp(sys, 0x98), 0xAD8);
    const uint32_t r = FUN_0052dc20_Call240(obj, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys)), 0x006864E0u, 0u);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t x = h2::callThis<uint32_t>(0x00424310, helper, r);
    h2::wr<uint32_t>(self, 0x80, x);
    return x;
}

} // namespace h2::impl
