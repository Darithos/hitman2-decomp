// FUN_0044d300 -- 0x0044D300 -- zprojectmarks.cpp method: pop the next free slot index of a ring of 1-byte ids (a free list stack at this+0x48, else a ring over the byte table at this+0x44).
//
//   uint32_t __thiscall FUN_0044d300(void* this);   // plain RET, no stack argument
//
//   n = [this+0x30];
//   if (n != 0) { stack = [this+0x48]; r = [stack]; [this+0x30] = --n; [stack] = [stack + 4*n]; return r; }      // pops the free-list stack (dword at +0 is the previous top, read BEFORE the store)
//   last = [this+0x1C] - 1;  w = [this+0x34];
//   if (w != last) { [this+0x34] = w + 1; return w; }                                                          // EAX = the old [this+0x34]
//   p = [this+0x3C];  id = byte [ [this+0x44] + p ];  [this+0x3C] = p + 1;
//   0x0044D0F0(this, id);                                                                                       // thiscall, one stack argument, RET 4
//   [this+0x3C] = [this+0x3C] & ([this+0x1C] - 1);  return id;                                                  // EAX = id (movzx byte): the call's result is overwritten
//
// Convention from the asm: ECX read first, plain RET, no stack argument. EDI is saved/restored by the original on the last path.
// Verified in the function lab (tests/lab/FUN_0044d300.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0044d300(void* self, void* /*edx*/) {
    uint32_t n = h2::rd<uint32_t>(self, 0x30);
    if (n != 0u) {
        void* const stack = h2::rdp(self, 0x48);
        const uint32_t r = h2::rd<uint32_t>(stack, 0);
        --n;
        h2::wr<uint32_t>(self, 0x30, n);
        h2::wr<uint32_t>(stack, 0, h2::rd<uint32_t>(stack, 4u * n));
        return r;
    }
    const uint32_t last = h2::rd<uint32_t>(self, 0x1C) - 1u;
    const uint32_t w = h2::rd<uint32_t>(self, 0x34);
    if (w != last) {
        h2::wr<uint32_t>(self, 0x34, w + 1u);
        return w;
    }
    const uint32_t p = h2::rd<uint32_t>(self, 0x3C);
    const uint32_t id = h2::rd<uint8_t>(h2::rdp(self, 0x44), p);
    h2::wr<uint32_t>(self, 0x3C, p + 1u);
    h2::callThis<uint32_t>(0x0044D0F0, self, id);
    const uint32_t mask = h2::rd<uint32_t>(self, 0x1C) - 1u;
    const uint32_t q = h2::rd<uint32_t>(self, 0x3C);
    h2::wr<uint32_t>(self, 0x3C, q & mask);
    return id;
}

} // namespace h2::impl
