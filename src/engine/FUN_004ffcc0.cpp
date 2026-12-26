// FUN_004ffcc0 -- 0x004FFCC0 -- a vtable method (data ref 0x006560DC, a level-control class slot, mission-load initialiser): run the base initialiser 0x00506310 on this, fetch the engine's
// global-com object (0x00422260 on [g_pSysInterface]+0x98) and make one virtual call on it: slot 8 (0x68C708, 0x68D2F8). Returns that call's result.
//
//   uint32_t __thiscall FUN_004ffcc0(void* this);        // plain RET, no stack argument; ECX = this is handed on UNREAD to 0x00506310; EAX = the slot-8 call's result (see below)
//
//   0x00506310(this);                                    // __thiscall, no stack argument, plain RET (reads ECX first); result dead (EAX is overwritten by `mov eax,[g]`)
//   eng = [[0x006A8C64]+0x98];                           // the global pointer, read once
//   o   = 0x00422260(eng);                               // `mov eax,[0x006A8C84] ; ret`, ECX is not read: a full-EAX pointer; unchecked
//   return o.vf8(0x0068C708, 0x0068D2F8);                // call [vt+0x20]: two stack arguments (0x68D2F8 pushed first); the function ends in `call edx ; ret`: the result is its EAX
//
// Callee-EAX (R1): a virtual target can return without writing EAX. At the call the original has EAX = o (the receiver itself: `mov edx,[eax] ... mov ecx,eax`) and EDX = the vtable
// pointer, so the call goes through a naked preload thunk (ECX = EAX = o, EDX = [o], two arguments) and the test's slot-8 mock is a naked pass-through that sometimes returns its entry
// EAX. The slot arity (RET 8) is the mock's shape; the receiver is a loaded pointer (any class). 0x0068C708 / 0x0068D2F8 are addresses of .data strings: h2::gaddr.
// No direct caller (vtable slot only).
// Verified in the function lab (tests/lab/FUN_004ffcc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,recv ; mov eax,ecx ; mov edx,[ecx] ; push a2 ; push a1 ; call [edx+0x20]      (EAX = the receiver, EDX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall FUN_004ffcc0_Call8(void* /*recv*/, const void* /*a1*/, const void* /*a2*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x20]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004ffcc0(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00506310, self);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422260, eng)));
    return FUN_004ffcc0_Call8(o, h2::gaddr(0x0068C708), h2::gaddr(0x0068D2F8));
}

} // namespace h2::impl
