// FUN_00454760 -- 0x00454760 -- assign a dword: if (src != this) *(uint32_t*)this = *src; returns this.
//
//   void* __thiscall FUN_00454760(void* this, const uint32_t* src);        // RET 4; EAX = this (ECX at entry, copied by `mov eax,ecx` first) on both paths
//
//   mov eax,ecx ; mov ecx,[esp+4] ; cmp eax,ecx ; jz done ; mov ecx,[ecx] ; mov [eax],ecx ; done: ret 4
// Convention: ECX is read first (`mov eax,ecx`) and the function ends in `ret 4`: __thiscall with one stack argument. Checked at the callers (0x0045469D in ZSNDOBJ, 0x004608A3,
// 0x00488A76, 0x004900F6 ...): `mov ecx,<object> ; push <ptr> ; call 0x454760`. (ZSNDOBJ_ctor already calls it as callThis(0x454760, S+0x64, &local).)
// EAX AT THE RET: `this`, all 32 bits, on both paths (written by `mov eax,ecx` before the branch).
// Verified in the function lab (tests/lab/FUN_00454760.cpp), including the src == this path. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00454760(void* self, void* /*edx*/, const void* src) {
    if (self != src) {
        h2::wr<uint32_t>(self, 0x00, h2::rd<uint32_t>(src, 0x00));
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
