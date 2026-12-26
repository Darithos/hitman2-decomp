// FUN_005bcc90 -- 0x005BCC90 -- copy this object's first 36 bytes (a 3x3 float block) to `dst` through 0x005C2080.
//
//   uint32_t __thiscall FUN_005bcc90(void* this, void* dst);        // RET 4; EAX = the CALLER's EAX on entry (see below)
//
//   0x005C2080(ECX = dst, EDX = this);                  // register convention: `rep movsd` of 9 dwords from [EDX] to [ECX]; plain RET; it never writes EAX
//
// EAX AT THE RET: the original never writes EAX (`mov edx,ecx ; mov ecx,[esp+4] ; call ; ret 4`) and 0x005C2080 (push esi/edi, mov edi,ecx, mov ecx,9, mov esi,edx, rep movsd, pop, ret) leaves it alone
// too, so the function returns the CALLER's EAX unchanged: second parameter `entryEax` (the hook stub copies the caller's EAX into EDX). (The hook stub's EDX is free here: the original overwrites EDX.)
// Callee 0x005C2080 is a true register convention (ECX = destination, EDX = source), called through h2::resolveCall so the lab can stand a mock in.
// Convention from the asm (ECX read before written, `RET 4`) and the callers (SetObjectTM 0x0049168F, SetCamTaget ... `push dst ; call`): __thiscall, one stack argument.
// Verified in the function lab (tests/lab/FUN_005bcc90.cpp): the callee is a naked EAX pass-through mock; the full EAX is compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005bcc90(void* self, uint32_t entryEax, void* dst) {
    reinterpret_cast<void(__fastcall*)(void*, void*)>(h2::resolveCall(0x005C2080))(dst, self);
    return entryEax;
}

} // namespace h2::impl
