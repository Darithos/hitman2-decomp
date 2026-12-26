// FUN_0044bfb0 -- 0x0044BFB0 -- zprojectmarks.cpp constructor: runs the base constructor 0x00455100(a1, a2, a3) on this, clears eight fields, stores vtable 0x00645018 and the floats 8.0f (0x41000000) at +0x28 and
// 10.0f (0x41200000) at +0x2C; returns this.
//
//   uint32_t __thiscall FUN_0044bfb0(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC; EAX = this (`mov eax,esi`)
//
//   0x00455100(this, a1, a2, a3);       // thiscall, three stack arguments, RET 0xC (calls.txt); a1 is pushed last (first argument), a3 first
//   [this+0x38] = [this+0x3C] = [this+0x30] = [this+0x34] = [this+0x24] = [this+0x1C] = [this+0x20] = [this+0x18] = 0;   // in this order
//   [this] = 0x00645018;  [this+0x28] = 0x41000000;  [this+0x2C] = 0x41200000;
//   return this;
//
// The base call's result is overwritten (`xor eax,eax` / `mov eax,esi`): no callee-EAX issue. Caller not looked up: a constructor with `ret 0xC`, ECX = the object (read at entry).
// Verified in the function lab (tests/lab/FUN_0044bfb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0044bfb0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0x38, 0u);
    h2::wr<uint32_t>(self, 0x3C, 0u);
    h2::wr<uint32_t>(self, 0x30, 0u);
    h2::wr<uint32_t>(self, 0x34, 0u);
    h2::wr<uint32_t>(self, 0x24, 0u);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    h2::wr<uint32_t>(self, 0x20, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x00645018u);
    h2::wr<uint32_t>(self, 0x28, 0x41000000u);
    h2::wr<uint32_t>(self, 0x2C, 0x41200000u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
