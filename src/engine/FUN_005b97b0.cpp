// FUN_005b97b0 -- 0x005B97B0 -- (iozip.cpp by its neighbours; no Ghidra function: reached only by the tail jmp at 0x0041B233 of the verified thunk FUN_0041b230) swap the dword at
// this+0x218: store the argument there and return the previous value.
//
//   uint32_t __thiscall FUN_005b97b0(void* this, uint32_t v);     // RET 4; EAX = the old [this+0x218]
//
//   mov edx,[esp+4] ; mov eax,[ecx+0x218] ; mov [ecx+0x218],edx ; ret 4
//
// EAX is written in full on the only path. Read before the store, like the original.
// Verified in the function lab (tests/lab/FUN_005b97b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b97b0(void* self, void* /*edx*/, uint32_t v) {
    const uint32_t old = h2::rd<uint32_t>(self, 0x218);
    h2::wr<uint32_t>(self, 0x218, v);
    return old;
}

} // namespace h2::impl
