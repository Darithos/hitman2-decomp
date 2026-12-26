// ZGEOM::vf091 -- 0x0043CF40 -- call 0x005D6090 on the object at this->0x8 with the two arguments; report false.
//
//   uint32_t __thiscall ZGEOM_vf091(ZGEOM* this, uint32_t a, uint32_t b);                              // RET 8; AL = 0, bits 8..31 of EAX = bits 8..31 of b (see below)
//
// 0x005D6090(this->0x8, a, b);  return (EAX after the call) & 0xFFFFFF00;                              // the original ends with `xor al,al`
//
// EAX AT THE RET (it was `bool` until 2026-10-11): the original loads EAX = b (`mov eax,[esp+8]`) before it pushes the two arguments and calls 0x005D6090, and nothing else writes EAX
// until the final `xor al,al`. The helper (original code) is `XOR AL,AL; RET 8`: it writes only AL, so the EAX at the call (= b) survives in bits 8..31, and the function returns
// (b & 0xFFFFFF00). A C++ call cannot choose EAX, so the helper is called through a small naked thunk (ZGEOM_vf091_CallEax2) that loads ECX = this->8, EAX = b and pushes (a, b) exactly like the
// original, and the result then gets the original's own `xor al,al` (& 0xFFFFFF00). Bits 8..31 are thereby what the original leaves, whatever the callee does with them.
// Verified in the function lab (tests/lab/ZGEOM_vf091.cpp), full EAX compared; the mock of 0x005D6090 is a naked pass-through that logs the EAX it is entered with and sometimes returns without
// writing EAX / writes only AL / writes all of it. Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- an original __thiscall callee with TWO stack arguments (RET 8) that may return without writing all of EAX.
// (a1 is the first C argument, pushed last; the callee pops 8 bytes, this thunk pops its own 5 dwords.)
__declspec(naked) uint32_t __stdcall ZGEOM_vf091_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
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
} // namespace

uint32_t __fastcall ZGEOM_vf091(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    const uint32_t holder = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rdp(self, 0x8)));
    const uint32_t r = ZGEOM_vf091_CallEax2(h2::resolveCall(0x005D6090u), holder, b, a, b);      // EAX at the call = b
    return r & 0xFFFFFF00u;                                                                       // xor al,al
}

} // namespace h2::impl
