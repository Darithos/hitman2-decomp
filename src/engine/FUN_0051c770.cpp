// FUN_0051c770 -- 0x0051C770 -- ZHITMAN2 predicate (caller 0x0051509F in CanOperateObject): vf311() is non-zero AND the byte at +0x1170 is non-zero.
//
//   uint32_t __thiscall FUN_0051c770(void* this);        // plain RET, no stack argument
//
//   r = this.vf311() ;                                    // `mov eax,[esi] ; call [eax+0x4DC]`, ECX = this, no stack argument (slot target 0x00481080, plain RET), EAX = the vtable pointer at the call
//   if (r != 0 && [this+0x1170] != 0) return (r & 0xFFFFFF00) | 1 ;      // `mov al,1`
//   return r & 0xFFFFFF00 ;                                              // `xor al,al`  (r == 0 -> EAX = 0)
//
// EAX AT THE RET: the call result with only AL replaced (`mov al,1` / `xor al,al`), so bits 8..31 are the virtual callee's. The test `test eax,eax` is on the FULL EAX. The slot may be
// overridden by a subclass and may return without writing EAX (EAX = the vtable pointer then), so the call goes through a naked thunk that enters it with EAX = [this], as the original does.
// Verified in the function lab (tests/lab/FUN_0051c770.cpp; leaky naked slot mock). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+off]   -- a virtual method with no stack argument that may return without writing EAX (EAX = eaxIn at the call).
__declspec(naked) uint32_t __stdcall FC770_VCallEax0(uint32_t /*obj*/, uint32_t /*off*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 12]
        call dword ptr [edx]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0051c770(void* self, void* /*edx*/) {
    const uint32_t r = FC770_VCallEax0(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), 0x4DCu, h2::rd<uint32_t>(self, 0));
    if (r != 0u && h2::rd<uint8_t>(self, 0x1170) != 0u) return (r & 0xFFFFFF00u) | 1u;
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
