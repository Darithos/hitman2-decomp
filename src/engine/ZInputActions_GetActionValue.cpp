// ZInputActions::GetActionValue(name) -- 0x00409470 (ZInputActions vtable 0x0063B758, slot 31 at 0x0063B7D4) -- the value (a signed byte) of the action called `name`.
//
//   uint32_t __thiscall ZInputActions_GetActionValue(ZInputActions* this, const char* name);     // RET 4; EAX = the slot-30 target's EAX (see below)
//
// base = this->vf20(name);                    // slot 0x50 = 0x00409060 (GetActionBase by name, RET 4), EAX at the call = the vtable pointer (`mov eax,[esi]`)
// return this->vf30(base);                    // slot 0x78 = 0x00409490 (GetActionValue(base), RET 4), EAX at the call = base
//
// EAX at the RET = the slot-30 result. 0x00409490 writes only AL on most paths (`mov al,..`, `xor al,al`), so bits 8..31 are the EAX it was called with (= base), or what its own
// inner calls left: both calls go through the naked thunk CallThisEax1 (ECX, EAX and the stack argument loaded like the original).
// Limit: 0x00409490 -> 0x00409B10 `and eax,ebx` ORs the CALLER'S EBX into bits 8..31 on a recursive chain; a C++ body cannot hand the caller's EBX on.
// Decided from the asm: __thiscall, one stack argument, RET 4 (callers: the vtable 0x0063B7D4, and CheckActionDigital's `call [eax+0x7C]` pushes one argument).
// Verified in the function lab (tests/lab/ZInputActions_GetActionValue.cpp), full EAX compared; both slot mocks are naked pass-throughs. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZInputActions_GetActionValue_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZInputActions_GetActionValue(void* self, void* /*edx*/, const void* name) {
    const uint32_t vt = rd<uint32_t>(self, 0);
    const uint32_t base = ZInputActions_GetActionValue_CallThisEax1(rd<uint32_t>(rdp(self, 0), 20u * 4u), u32(self), vt, u32(name));      // call [vt+0x50]
    return ZInputActions_GetActionValue_CallThisEax1(rd<uint32_t>(rdp(self, 0), 30u * 4u), u32(self), base, base);                        // vtable re-read; call [vt+0x78]
}

} // namespace h2::impl
