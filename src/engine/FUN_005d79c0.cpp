// FUN_005d79c0 -- 0x005D79C0 -- push one dword onto a growable dword array (scriptengine.cpp), then call 0x005E66D0 on the pushed value.
//
//   uint32_t __thiscall FUN_005d79c0(void* this, uint32_t value);     // RET 4; EAX = result of the last call 0x005E66D0 (writes all of EAX, see FUN_005e66d0)
//
//   fields (packed): [this+0x18] data pointer, [this+0x1c] capacity, [this+0x20] count.
//   same growth as FUN_005e66f0 (alloc 0x005D4FD0(cap*8) cdecl, copy loop, free 0x005F4400(old) cdecl, capacity = cap*2); data[count] = value; count++;
//   return 0x005E66D0(ECX = value);          // `mov ecx,[esp+8]` is left in ECX: the callee receives the VALUE as its this
//
// Pad: a `nop` at 0x005D79EF inside the size (1 byte, skipped in this version). Verified in tests/lab/FUN_005d79c0.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d79c0(void* self, void* /*edx*/, uint32_t value) {
    const uint32_t cap = h2::rd<uint32_t>(self, 0x1c);
    if (h2::rd<uint32_t>(self, 0x20) >= cap) {
        void* const old = h2::rdp(self, 0x18);
        const uint32_t nd = h2::callCdecl<uint32_t>(0x005D4FD0, cap * 8u);
        h2::wr<uint32_t>(self, 0x18, nd);
        if (h2::rd<uint32_t>(self, 0x1c) != 0) {
            uint32_t i = 0;
            do {
                void* const dst = h2::rdp(self, 0x18);
                h2::wr<uint32_t>(dst, i * 4u, h2::rd<uint32_t>(old, i * 4u));
                ++i;
            } while (i < h2::rd<uint32_t>(self, 0x1c));
        }
        h2::callCdecl<uint32_t>(0x005F4400, reinterpret_cast<uint32_t>(old));
        h2::wr<uint32_t>(self, 0x1c, cap * 2u);
    }
    const uint32_t n = h2::rd<uint32_t>(self, 0x20);
    void* const data = h2::rdp(self, 0x18);
    h2::wr<uint32_t>(data, n * 4u, value);
    h2::wr<uint32_t>(self, 0x20, h2::rd<uint32_t>(self, 0x20) + 1u);
    return h2::callThis<uint32_t>(0x005E66D0, reinterpret_cast<void*>(static_cast<uintptr_t>(value)));
}

} // namespace h2::impl
