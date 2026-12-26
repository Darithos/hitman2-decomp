// ZLNKOBJ vtable slot 111 -- 0x0047C4C0 -- base-class step, then if the other object answers "yes" (AL != 0) to its vf115(0x200006), call this.vf176(other).
//
//   uint32_t __thiscall ZLNKOBJ_vf111(ZLNKOBJ* this, ZGEOM* other);                  // RET 4; EAX = the last call's full result (vf176's, or vf115's when AL == 0)
//
// callThis(0x0043C870, this, other);                                                // `mov eax,[ecx]; jmp [eax+0x4c]` = this.vf19(other), result ignored
// r = other.vf115(0x200006);  if (AL(r) != 0) return this.vf176(other);  return r;   // the TEST AL,AL / JZ leaves EAX untouched: the whole vf115 result (junk above AL included) is returned
//
// EAX AT THE CALLS (review fix, eax audit; HOOKED in the played set): `this.vf176(other)` is entered with EAX = r, the full vf115 result (`test al,al ; jz` and `mov edx,[esi]` do not write
// EAX). vf176's targets 0x0047C500 (ZLNKOBJ and descendants), 0x00473250, 0x004BF5D0, 0x00484B70 can return without writing EAX, which hands the caller's EAX back, so the ORIGINAL returns
// r when vf176 does that. A plain C++ call returns whatever EAX the compiler held. Both virtual calls therefore go through a naked thunk (ZLNKOBJ_vf111_CallEax1) that loads ECX and EAX
// like the original and pushes the argument:
//   other.vf115(0x200006):  ECX = other, EAX = other's vtable pointer (`mov eax,[edi]`)      -> r
//   this.vf176(other):      ECX = this,  EAX = r                                              -> the returned EAX
// (vf115's only known target, 0x0043E880, writes EAX fully, but the preload costs nothing and keeps the original's register state.)
//
// Verified in the function lab (tests/lab/ZLNKOBJ_vf111.cpp), full EAX compared; both slot mocks are naked EAX pass-through stubs.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX; this thunk pops its own 4 dwords.
__declspec(naked) uint32_t __stdcall ZLNKOBJ_vf111_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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
// The method pointer in slot `slot` of the vtable at address `vt`.
inline uintptr_t slotOf(uint32_t vt, unsigned slot) { return rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZLNKOBJ_vf111(void* self, void* /*edx*/, void* other) {
    h2::callThis<uint32_t>(0x0043C870, self, other);
    const uint32_t vto = rd<uint32_t>(other, 0);                                         // MOV EAX,[EDI]: also the EAX at the call
    const uint32_t r = ZLNKOBJ_vf111_CallEax1(slotOf(vto, 115), u32(other), vto, 0x200006u);
    if ((r & 0xFFu) == 0) return r;
    const uint32_t vts = rd<uint32_t>(self, 0);                                          // MOV EDX,[ESI]
    return ZLNKOBJ_vf111_CallEax1(slotOf(vts, 176), u32(self), r, u32(other));           // EAX = r
}

} // namespace h2::impl
