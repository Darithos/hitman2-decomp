// FUN_00425130 -- 0x00425130 -- constructor of an engine-database table object (enginedatabase.cpp): store the vtable and three sizes, allocate two arrays of 4-byte elements, clear counters.
//
//   uint32_t __thiscall FUN_00425130(void* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 0xC; EAX = this (`mov eax,esi`)
//
//   [this] = 0x0063F584 (vtable);  [this+0x1C] = a1;  [this+0x20] = a2;  [this+0x24] = a3;
//   [this+4] = alloc(a1 * 4);       // call 0x004DFA10 (__cdecl, one argument, `add esp,8` after both calls; the allocator)
//   [this+8] = alloc(a2 * 4);
//   [this+0x10] = 0; [this+0x14] = 0; [this+0x18] = 0; byte [this+0x28] = 0;
//   return this;
// The EAX of the allocator is stored, never returned: the final `mov eax,esi` overwrites it (callee-EAX rule does not apply).
// Verified in the function lab (tests/lab/FUN_00425130.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00425130(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::wr<uint32_t>(self, 0x00, 0x0063F584u);
    h2::wr<uint32_t>(self, 0x1C, a1);
    h2::wr<uint32_t>(self, 0x20, a2);
    h2::wr<uint32_t>(self, 0x24, a3);
    h2::wr<uint32_t>(self, 0x04, h2::callCdecl<uint32_t>(0x004DFA10, a1 * 4u));
    h2::wr<uint32_t>(self, 0x08, h2::callCdecl<uint32_t>(0x004DFA10, a2 * 4u));
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint8_t>(self, 0x28, 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
