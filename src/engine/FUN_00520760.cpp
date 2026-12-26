// FUN_00520760 -- 0x00520760 -- ZHITMAN2 (callers 0x0051D59F in ToggleNightvisionGoggles, 0x00515E47 in ClassCommand, 0x0051EF4A in ZHITMAN2_vf338_Die): consume the pending flag (0x00520820), then call this.vf291(0, 0, 0, 0, 0xFFFFFFFF).
//
//   uint32_t __thiscall FUN_00520760(void* this);        // plain RET, no stack argument
//
//   0x00520820(this) ;                                     // __thiscall, no stack argument (plain RET), result dropped (the next instruction `xor eax,eax` overwrites EAX)
//   return this.vf291(0, 0, 0, 0, 0xFFFFFFFF) ;            // `call [ebx+0x48C]`, ebx = [this], FIVE stack dwords (0 pushed + a 16-byte block {0,0,0,-1}: the slot target 0x0051F620 is RET 0x14), ECX = this, EAX = 0
//
// EAX AT THE RET: the virtual callee's EAX untouched. The slot may be overridden and may return without writing EAX, and EAX at the call is 0 (`xor eax,eax` is the last write), so the call goes
// through a naked thunk that loads EAX = 0 and pushes the five dwords like the original (the 16-byte block is passed by value: the callee pops it with RET 0x14). EBX/EBP/EDI/ESI are saved and
// restored; the original builds the block in a `sub esp,0x10` area, the thunk pushes the same dwords.
// Verified in the function lab (tests/lab/FUN_00520760.cpp; leaky naked slot mock). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t bitsOf(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// push a4..a0 (a0 = first C argument) ; mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+off]   -- FIVE stack arguments; EAX = eaxIn at the call.
__declspec(naked) uint32_t __stdcall F760_VCallEax5(uint32_t /*obj*/, uint32_t /*off*/, uint32_t /*eaxIn*/, uint32_t /*a0*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/) {
    __asm {
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        mov  ecx, [esp + 24]
        mov  edx, [ecx]
        add  edx, [esp + 28]
        mov  eax, [esp + 32]
        call dword ptr [edx]
        ret  32
    }
}
} // namespace

uint32_t __fastcall FUN_00520760(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00520820, self);
    return F760_VCallEax5(bitsOf(self), 0x48Cu, 0u, 0u, 0u, 0u, 0u, 0xFFFFFFFFu);
}

} // namespace h2::impl
