// FUN_0041ad10 -- 0x0041AD10 -- vtable slot 52 of the heap-wrapper classes (0x0063C148 / 0x0063C228): store three dwords (a rotation of its arguments) into the object.
//
//   uint32_t __thiscall FUN_0041ad10(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = a2 (the last `mov eax,[esp+8]`, a full dword)
//
//   [this+8] = a3;  [this+0xC] = a1;  [this+0x10] = a2;  return a2;
// EAX is loaded from the stack (first a3, last a2: `mov eax,[esp+8]` feeds the `[ecx+0x10]` store and stays in EAX), so the function returns its second argument.
// Convention: vtable-only (ECX = this), RET 0xC.
// Verified in the function lab (tests/lab/FUN_0041ad10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_0041ad10(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    wr<uint32_t>(self, 0x8, a3);
    wr<uint32_t>(self, 0xC, a1);
    wr<uint32_t>(self, 0x10, a2);
    return a2;
}

} // namespace h2::impl
