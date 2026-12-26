// ZIKLNKOBJ vtable slot 171 -- 0x00471800 -- run the ZLNKOBJ_vf171 base (0x0047E9C0) on the argument, then call this.vf193(1).
//
//   uint32_t __thiscall ZIKLNKOBJ_vf171(ZIKLNKOBJ* this, void* a1);        // RET 4; EAX = the EAX the vf193(1) call leaves, see below
//
// r = callThis(0x0047E9C0, this, a1);          // __thiscall, RET 4; the result is NOT discarded: it is the EAX the next call is entered with
// return this.vf193(1);                        // `mov edx,[esi] ; push 1 ; mov ecx,esi ; call [edx+0x304]`; the vtable is read AFTER the base call
//
// EAX AT THE RET (callee-EAX rule): slot 193 is 0x0047E340 (`ret 4`, a bare stub that never writes EAX) in the vtable of every class that holds this method (ZIKLNKOBJ, ZCTRLIKLNKOBJ,
// ZLNKWHANDS, ZPlayer, ZHITMAN2, ZActor, ZTRACKLNKHM2; data\vtables_raw.json). Such a callee hands back the EAX it was entered with, and in the original that is the result of the
// 0x0047E9C0 call (only `mov edx,[esi]`, `push 1`, `mov ecx,esi` sit between them). A plain C++ vcall would return whatever EAX the compiler held, so the call goes through a
// naked thunk (ZIKLNKOBJ_vf171_CallEax1) that loads ECX, EAX and the stack argument like the original. 0x0047E9C0 itself overwrites EAX at 0x0047E9D3
// (`mov eax,[ebp+8]`) before any path can return, so its result does not depend on the EAX we enter it with (tools\audit_callee_eax.py: not leaky).
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf171.cpp), full EAX compared; the slot-193 mock is a naked pass-through that sometimes returns its entry EAX unchanged.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZIKLNKOBJ_vf171_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
// The method pointer in slot `slot` of obj's vtable (the original reads the vtable right before the call).
inline uintptr_t vslot(const void* obj, unsigned slot) { return rd<uint32_t>(rdp(obj, 0), slot * 4u); }
} // namespace

uint32_t __fastcall ZIKLNKOBJ_vf171(void* self, void* /*edx*/, void* a1) {
    const uint32_t r = h2::callThis<uint32_t>(0x0047E9C0, self, a1);
    return ZIKLNKOBJ_vf171_CallEax1(vslot(self, 193), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), r, 1u);
}

} // namespace h2::impl
