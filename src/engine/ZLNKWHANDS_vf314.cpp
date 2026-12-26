// ZLNKWHANDS::vf314 -- 0x00481100 -- hand `a` (and 0) to vf171 of the object vf309 returns, if any.
//
//   uint32_t __thiscall ZLNKWHANDS_vf314(ZLNKWHANDS* this, uint32_t a);                                         // RET 4; RETURNS (EAX) 0 if vf309 returned null, else what vf171 returns (callers use it)
//
// r = this.vf309();  if (r) return r.vf171(a, 0);  return 0;   (when r is null the original leaves that null r in EAX)
//
// EAX AT THE vf171 CALL (HOOKED in the played set; fixed 2026-10-11): the original reaches `CALL [EDX+0x2AC]` with EAX = r (the vf309 result: `MOV EDX,[EAX]` / `MOV ECX,EAX` do not touch it)
// and the call is the last instruction that writes EAX. A vf171 implementation that returns without writing EAX completely hands that EAX back; the one in the vtable of ZWINGROUP /
// ZWinGfxHandler / ZWINDOWS / ZPANEL / CGfxHandlerHitman2 is exactly that (0x00486160 = `xor al,al ; ret 4`, so EAX = (r & 0xFFFFFF00)). A plain C++ vcall returns whatever EAX the compiler had,
// so the call goes through a small naked thunk (ZLNKWHANDS_vf314_CallVf171) that loads ECX = EAX = r, reads the vtable from EAX into EDX and pushes (a, 0), exactly like the original.
// (vf309 itself, 0x00481070, overwrites EAX first thing, so its result r is the same however it is called.)
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf314.cpp), full EAX compared; the vf171 mock is a naked EAX pass-through that sometimes writes no / only the low byte of EAX.
// (MSVC 2022 /O2 happens to keep EAX = r across a plain `vcall` here -- it loads the vtable into EDX -- so the lab does not fail on a plain call by itself; the thunk makes the
// result independent of code generation. A deliberately wrong preload, e.g. EAX = the vtable pointer, does fail the lab.)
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
// mov ecx, r ; mov eax, r ; mov edx, [eax] ; push 0 ; push a ; call [edx + 0x2AC]   (vtable slot 171, __thiscall, two stack arguments, RET 8; this thunk pops its own two dwords)
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf314_CallVf171(void* r, uint32_t a) {
    __asm {
        push 0
        push dword ptr [esp + 12]                           // a
        mov  ecx, [esp + 12]                                // r
        mov  eax, ecx
        mov  edx, [eax]
        call dword ptr [edx + 0x2AC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf314(void* self, void* /*edx*/, uint32_t a) {
    void* const r = h2::vcall<void*>(self, 309);
    if (r != nullptr) return ZLNKWHANDS_vf314_CallVf171(r, a);
    return 0;                                                       // TEST EAX,EAX / JZ: EAX is still the null r
}

} // namespace h2::impl
