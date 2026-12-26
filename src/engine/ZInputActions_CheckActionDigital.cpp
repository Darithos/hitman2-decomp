// ZInputActions::CheckActionDigital(name, arg2) -- 0x00409200 (ZInputActions vtable 0x0063B758, slot 8 at 0x0063B778) -- is the action pressed hard enough to count as a digital press:
// CheckAction(a1, a2) succeeded and |GetActionValue(a1)| > 0x40.
//
//   uint32_t __thiscall ZInputActions_CheckActionDigital(ZInputActions* this, void* a1, void* a2);   // RET 8; EAX: see below
//
// r = this->vf14(a1, a2);                      // slot 0x38 = 0x004092E0 (CheckAction, RET 8), EAX at the call = the vtable pointer (`mov eax,[esi]`); a1 is the first argument
// if ((r & 0xFF) == 0) return r;               // EAX = the callee's, only AL tested
// v = (int8_t) this->vf31(a1);                 // slot 0x7C = 0x00409470 (GetActionValue, RET 4), EAX at the call = r
// return abs(v) > 0x40;                        // movsx eax,al; cdq; xor eax,edx; sub eax,edx; cmp eax,0x40; setg al
//
// EAX at the RET: path 1 = the slot-14 result in full (0x004092E0 returns the slot-11 EAX: AL = 0, bits 8..31 are whatever that left, so the call is thunk-loaded with EAX = the
// vtable pointer); path 2 = abs() of a sign-extended byte is 0..128, so bits 8..31 are 0 and `setg al` makes EAX exactly 0 or 1: returned as 0u/1u (never `bool`: path 1 needs all 32 bits).
// Both calls go through the naked thunks (ECX, EAX and the stack arguments like the original).
// Limit: the slot targets reach 0x00409B10 whose `and eax,ebx` ORs the CALLER'S EBX into bits 8..31 of path 1; a C++ body cannot hand the caller's EBX on.
// Decided from the asm: __thiscall, 2 stack arguments, RET 8.
// Verified in the function lab (tests/lab/ZInputActions_CheckActionDigital.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZInputActions_CheckActionDigital_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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
__declspec(naked) uint32_t __stdcall ZInputActions_CheckActionDigital_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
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

uint32_t __fastcall ZInputActions_CheckActionDigital(void* self, void* /*edx*/, void* a1, void* a2) {
    const uint32_t vt = rd<uint32_t>(self, 0);
    const uint32_t r = ZInputActions_CheckActionDigital_CallThisEax2(rd<uint32_t>(rdp(self, 0), 14u * 4u), u32(self), vt, u32(a1), u32(a2));      // call [vt+0x38]
    if ((r & 0xFFu) == 0) return r;
    const uint32_t v = ZInputActions_CheckActionDigital_CallThisEax1(rd<uint32_t>(rdp(self, 0), 31u * 4u), u32(self), r, u32(a1));               // vtable re-read; call [vt+0x7C]
    const int32_t s = static_cast<int8_t>(v & 0xFFu);
    const int32_t a = s < 0 ? -s : s;
    return a > 0x40 ? 1u : 0u;
}

} // namespace h2::impl
