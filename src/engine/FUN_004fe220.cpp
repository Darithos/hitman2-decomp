// FUN_004fe220 -- 0x004FE220 -- a vtable method (data ref 0x00655DDC, a level-control class slot, mission-load initialiser): run the base initialiser 0x00506310 on this, fetch the engine's
// global-com object (0x00422260 on [g_pSysInterface]+0x98) and make two virtual calls on it with fixed data addresses: slot 8 (0x68C708, 0x68D094) and slot 19 (0x68C6EC, 1).
// Returns the result of the slot-19 call.
//
//   uint32_t __thiscall FUN_004fe220(void* this);        // plain RET, no stack argument; ECX = this is handed on UNREAD to 0x00506310; EAX = the slot-19 call's result (see below)
//
//   0x00506310(this);                                    // __thiscall, no stack argument, plain RET (reads ECX first); result dead (EAX is overwritten by `mov eax,[g]`)
//   eng = [[0x006A8C64]+0x98];                           // the global pointer, read once
//   o   = 0x00422260(eng);                               // `mov eax,[0x006A8C84] ; ret`, ECX is not read: a full-EAX pointer (the ZEngineDataBase global-com object); unchecked
//   o.vf8(0x0068C708, 0x0068D094);                       // call [vt+0x20]: two stack arguments (pushed 0x68D094 first, so 0x68C708 is the first), result dead
//   return o.vf19(0x0068C6EC, 1);                        // call [vt+0x4C]: two stack arguments (pushed 1 first); the vtable is RE-READ (`mov eax,[esi]`); its result is the function's EAX
//
// Callee-EAX (R1): the original's `pop esi ; ret` leaves EAX = whatever the slot-19 target returns, and a virtual target can return without writing EAX: then EAX is the vtable pointer
// loaded just before the call (`mov eax,[esi]`). The call therefore goes through a naked preload thunk (ECX = o, EAX = [o], two arguments), and the test's slot-19 mock is a naked
// pass-through that sometimes returns its entry EAX. The slot arities (RET 8 each) are the mocks' shape; the receiver is a loaded pointer (any class), so they are not derivable from one vtable.
// 0x0068C708 / 0x0068D094 / 0x0068C6EC are addresses of .data objects (strings) passed on as pointers: h2::gaddr. No direct caller (vtable slot only).
// Verified in the function lab (tests/lab/FUN_004fe220.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,recv ; mov eax,[ecx] ; push a2 ; push a1 ; call [eax+0x4C]      (EAX = the vtable pointer at the call, as `mov eax,[esi]` leaves it)
__declspec(naked) uint32_t __stdcall FUN_004fe220_Call19(void* /*recv*/, const void* /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call dword ptr [eax + 0x4C]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004fe220(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00506310, self);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422260, eng)));
    h2::vcall<uint32_t>(o, 8, h2::gaddr(0x0068C708), h2::gaddr(0x0068D094));
    return FUN_004fe220_Call19(o, h2::gaddr(0x0068C6EC), 1u);
}

} // namespace h2::impl
