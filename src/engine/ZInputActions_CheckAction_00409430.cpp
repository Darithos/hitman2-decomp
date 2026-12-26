// ZInputActions::CheckAction(action, arg2) for a single action base -- 0x00409430 (ZInputActions vtable 0x0063B758, slot 13 at 0x0063B78C) -- the basic action check: not while actions are
// disabled, then the real check 0x0040B8B0 on the action.
//
//   uint32_t __thiscall ZInputActions_CheckAction_00409430(ZInputActions* this, ActionBase* action, void* a2);   // RET 8; EAX: see below
//
//   push ebp ; mov ebp,esp ; mov eax,ecx                       ; EAX = this from here on
//   if (a2 == 0) a2 = <the return address>;                    ; `push [ebp+4]; pop [ebp+0xC]`: stores the caller's return address into the (popped) a2 slot; a2 is never read again
//   if (action == 0) return this & ~0xFF;                      ; `xor al,al`: only AL written, EAX = this
//   if (this->disableCount /* [+0x1214] */ != 0) return this & ~0xFF;      ; EnableActions / DisableActions (0x00409550 / 0x00409560) dec / inc this counter
//   return 0x0040B8B0(action);                                 ; thiscall, RET 0, ECX = action; EAX at the call = this; its EAX is ours
//
// EAX at the RET: early exits = (this & 0xFFFFFF00); otherwise the 0x0040B8B0 result: that callee writes only AL on nearly every path (`xor al,al`, `mov al,1`, `and al,1`) and its tail
// jumps into 0x0040B5D0 do the same, so bits 8..31 are the EAX it was called with = `this`: the call goes through the naked thunk CallThisEax0 (ECX = action, EAX = this).
// The `a2 = return address` store goes to the caller's own stack slot that RET 8 pops: it is dead and cannot be written from C++ (the lab never sees it); the instructions are executed
// by the original with a2 == 0 in the test, and the result does not depend on it.
// Decided from the asm: __thiscall, 2 stack arguments, RET 8 (vtable 0x0063B78C is the only reference); the callee 0x0040B8B0 is thiscall RET 0 reading ECX = action.
// Verified in the function lab (tests/lab/ZInputActions_CheckAction_00409430.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- an original __thiscall method WITHOUT stack arguments (RET 0) that may return without writing all of EAX.
__declspec(naked) uint32_t __stdcall ZInputActions_CheckAction_00409430_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]             // fn
        mov  ecx, [esp + 8]             // ecxv
        mov  eax, [esp + 12]            // eaxIn
        call edx
        ret  12
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZInputActions_CheckAction_00409430(void* self, void* /*edx*/, void* action, void* /*a2*/) {
    if (action == nullptr) return u32(self) & 0xFFFFFF00u;
    if (rd<uint32_t>(self, 0x1214) != 0) return u32(self) & 0xFFFFFF00u;
    return ZInputActions_CheckAction_00409430_CallThisEax0(h2::resolveCall(0x0040B8B0), u32(action), u32(self));
}

} // namespace h2::impl
