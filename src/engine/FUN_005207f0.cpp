// FUN_005207f0 -- 0x005207F0 -- ZHITMAN2 (caller 0x005162A3 in ClassCommand): if the top of the control-mode stack (+0x11F0) is not 3, push mode 3, refresh the look vector (0x00520A90), set the byte
// at +0x11EF and run 0x00520950(1).
//
//   uint32_t __thiscall FUN_005207f0(void* this);        // plain RET, no stack argument
//
//   if ([this+0x11F0] == 3) return ;                      // EAX = the caller's EAX, untouched on this path
//   0x00520840(this, 3) ;                                  // __thiscall, ONE stack argument (RET 4), result dropped
//   r1 = 0x00520A90(this) ;                                // __thiscall, no stack argument (plain RET): it starts `mov eax,[ecx+0x11F0]` and keeps it: ALL of EAX is written
//   this->0x11EF = 1 ;                                     // byte, stored after r1 and before the next call
//   return 0x00520950(this, 1) ;                           // __thiscall, ONE stack argument (RET 4), ECX = this, EAX = r1 at the call
//
// EAX AT THE RET: the early path never writes EAX: `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX). The other path returns the result of 0x00520950 untouched; that callee has
// many paths that return after `mov al,..` (`test al,al ; jnz`) with bits 8..31 left as they entered, so EAX at its entry (= r1, the result of 0x00520A90, which writes all of EAX) matters:
// the call goes through a naked thunk that loads EAX = r1 and the argument like the original.
// Verified in the function lab (tests/lab/FUN_005207f0.cpp; leaky naked mock for 0x00520950). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t bitsOf(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// push a0 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- an original __thiscall callee with ONE stack argument that may return without writing EAX.
__declspec(naked) uint32_t __stdcall F7F0_CallThisEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a0*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_005207f0(void* self, uint32_t entryEax) {
    if (h2::rd<uint32_t>(self, 0x11F0) == 3u) return entryEax;
    h2::callThis<uint32_t>(0x00520840, self, 3u);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00520A90, self);
    h2::wr<uint8_t>(self, 0x11EF, 1u);
    return F7F0_CallThisEax1(h2::resolveCall(0x00520950), bitsOf(self), r1, 1u);
}

} // namespace h2::impl
