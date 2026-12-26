// ZPianoWirePart vtable slot 82 -- 0x00504FA0 -- call this.vf62(0x10, 0), this.vf62(0x20, 0), then tail-jump to 0x00455290 (ZSTDOBJ_vf082) with ECX = this.
//
//   uint32_t __thiscall ZPianoWirePart_vf082(ZPianoWirePart* this);               // RET 0 (the jump target's `ret` is ours); EAX = see below
//
//   this.vf62(0x10, 0);                     // slot 0xF8/4 = 62 (ZGEOM_vf062 = 0x0043D610, RET 8); result ignored
//   r = this.vf62(0x20, 0);                 // result stays in EAX
//   return 0x00455290(this);                // `mov ecx,esi ; pop esi ; jmp 0x00455290`: a TAIL CALL
//
// EAX AT THE RET: 0x00455290 (ZSTDOBJ_vf082: `mov ecx,[ecx+8]; test [ecx+0x3c],0x40000000; jz ret; push 0; push 0x2000000; call 0x5BBFA0; ret`) returns with a bare `ret` when
// the flag is clear, i.e. it hands back the EAX it was entered with, which in the original is the RESULT OF THE SECOND vf62 CALL (nothing touches EAX between that call and the jump).
// A C++ call cannot choose EAX, so the callee is called through a small naked thunk that loads ECX and EAX first (ZPianoWirePart_vf082_CallEax0).
// Verified in the function lab (tests/lab/ZPianoWirePart_vf082.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov edx, fn ; mov ecx, ecxv ; mov eax, eaxIn ; call edx   -- an original __thiscall callee (no stack arguments) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZPianoWirePart_vf082_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZPianoWirePart_vf082(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 62, 0x10u, 0u);
    const uint32_t r = h2::vcall<uint32_t>(self, 62, 0x20u, 0u);
    return ZPianoWirePart_vf082_CallEax0(h2::resolveCall(0x00455290), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), r);
}

} // namespace h2::impl
