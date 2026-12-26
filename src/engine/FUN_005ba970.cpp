// FUN_005ba970 -- 0x005BA970 -- copy the 36-byte (3x3 float) block at `src` into this object's start (0x005C2080) and flag it: this->0x3C |= 0x100000.
//
//   uint32_t __thiscall FUN_005ba970(void* this, void* src);        // RET 4; EAX = the CALLER's EAX on entry (see below)
//
//   0x005C2080(ECX = this, EDX = src);                  // register convention: `rep movsd` of 9 dwords from [EDX] to [ECX]; plain RET; it never writes EAX
//   this->0x3C |= 0x100000;
//
// EAX AT THE RET: the original never writes EAX (`mov edx,[esp+4]; push esi; mov esi,ecx; call; or [esi+0x3c],..; pop esi; ret 4`) and 0x005C2080 (push esi/edi, mov edi,ecx, mov ecx,9, mov esi,edx,
// rep movsd, pop, ret) leaves it alone too, so the function returns the CALLER's EAX unchanged: second parameter `entryEax` (the hook stub copies the caller's EAX into EDX).
// Callee 0x005C2080 is a true register convention (ECX = destination, EDX = source, no stack argument, plain RET), called here through h2::resolveCall so the lab can stand a mock in.
// Convention from the asm (ECX read before written, `RET 4`) and the callers (0x00596B9E, 0x00596DF7, 0x005BC6BF: `push src ; call`): __thiscall, one stack argument.
// Verified in the function lab (tests/lab/FUN_005ba970.cpp): the callee is a naked EAX pass-through mock; the full EAX is compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ba970(void* self, uint32_t entryEax, void* src) {
    reinterpret_cast<void(__fastcall*)(void*, void*)>(h2::resolveCall(0x005C2080))(self, src);
    h2::wr<uint32_t>(self, 0x3C, h2::rd<uint32_t>(self, 0x3C) | 0x100000u);
    return entryEax;
}

} // namespace h2::impl
