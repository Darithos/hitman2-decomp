// ZPianoWirePart vtable slot 83 -- 0x00504FD0 -- if the dword at +0x19 is zero set the byte at +0x18 to 1; then tail-jump to 0x0043E670 (ZGEOM_vf083) with ECX = this.
//
//   uint32_t __thiscall ZPianoWirePart_vf083(ZPianoWirePart* this);               // RET 0 (the jump target's `ret`); EAX = the callee's EAX, see below
//
//   v = *(uint32_t*)(this + 0x19);          // unaligned dword
//   if (v == 0) *(uint8_t*)(this + 0x18) = 1;
//   return 0x0043E670(this);                // tail call, EAX at the jump = v
//
// EAX AT THE RET: 0x0043E670 can return without writing EAX (its early exit `je 0x43e7af ... ret` skips every `mov eax`), so it hands back the EAX it was entered with, which in the original is
// v (`mov eax,[ecx+0x19]` is the last write to EAX). The callee is called through a naked thunk that loads ECX and EAX first (ZPianoWirePart_vf083_CallEax0). The callee is an SEH function
// (mocked in the lab).
// Verified in the function lab (tests/lab/ZPianoWirePart_vf083.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov edx, fn ; mov ecx, ecxv ; mov eax, eaxIn ; call edx   -- an original __thiscall callee (no stack arguments) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZPianoWirePart_vf083_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZPianoWirePart_vf083(void* self, void* /*edx*/) {
    const uint32_t v = rd<uint32_t>(self, 0x19);
    if (v == 0) wr<uint8_t>(self, 0x18, 1);
    return ZPianoWirePart_vf083_CallEax0(h2::resolveCall(0x0043E670), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), v);
}

} // namespace h2::impl
