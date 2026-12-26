// ZInputActions::CheckAction(name, arg2) -- 0x004092E0 (ZInputActions vtable 0x0063B758, slot 14 at 0x0063B790) -- look the action up by name and check it (second argument ignored).
//
//   uint32_t __thiscall ZInputActions_CheckAction(ZInputActions* this, const char* name, void* unused);   // RET 8; EAX = the slot-11 target's EAX (see below)
//
// base = this->vf20(name);                    // slot 0x50 = 0x00409060 (GetActionBase by name, RET 4), EAX at the call = the vtable pointer (`mov eax,[esi]`)
// return this->vf11(base, 0);                 // slot 0x2C = 0x004093A0 (CheckAction(base, a2), RET 8), EAX at the call = base; pushes 0 then base (base is the FIRST argument)
//
// The second stack argument of this function is never read (RET 8 pops it).
// EAX at the RET = the slot-11 result: 0x004093A0 starts with `xor al,al` and returns after writing only AL on several paths (a 0 / 1 byte), so bits 8..31 are the EAX it was called with
// (= base). Both calls go through the naked thunks CallThisEax1 / CallThisEax2 (ECX, EAX and the stack arguments loaded like the original).
// Limit: 0x004093A0 calls 0x00409B10 whose `and eax,ebx` ORs the CALLER'S EBX into bits 8..31 on a recursive chain; a C++ body cannot hand the caller's EBX on.
// Decided from the asm: __thiscall, 2 stack arguments, RET 8 (only the vtable reaches it; the same-slot caller 0x00409200 pushes two arguments).
// Verified in the function lab (tests/lab/ZInputActions_CheckAction.cpp), full EAX compared; both slot mocks are naked pass-throughs. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZInputActions_CheckAction_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
// the same with TWO stack arguments (RET 8): push a2, push a1 (a1 is the first C argument of the callee)
__declspec(naked) uint32_t __stdcall ZInputActions_CheckAction_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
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

uint32_t __fastcall ZInputActions_CheckAction(void* self, void* /*edx*/, const void* name, void* /*unused*/) {
    const uint32_t vt = rd<uint32_t>(self, 0);
    const uint32_t base = ZInputActions_CheckAction_CallThisEax1(rd<uint32_t>(rdp(self, 0), 20u * 4u), u32(self), vt, u32(name));             // call [vt+0x50]
    return ZInputActions_CheckAction_CallThisEax2(rd<uint32_t>(rdp(self, 0), 11u * 4u), u32(self), base, base, 0u);                           // vtable re-read; call [vt+0x2C]
}

} // namespace h2::impl
