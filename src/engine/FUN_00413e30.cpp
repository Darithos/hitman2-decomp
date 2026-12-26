// FUN_00413e30 -- 0x00413E30 -- sysinputhaptics.cpp: SAVE-side twin of FUN_00413f30: puts the stream a1 into mode 2 (slot 2) and writes the fields of this one after the other through the stream helper functions (values by value).
//   a1->vf2(2) (+8, 1 arg);   0x0042BE40(a1, [this+0xC], [this+0x10]);  0x0042BE40(a1, [this+0x4], [this+0x8]);   0x0042BDC0(a1, [this + 0x14 / 0x18 / 0x1C / 0x24 / 0x28 / 0x2C / 0x30 / 0x34 / 0x38 / 0x3C / 0x40 / 0x44 / 0x50 / 0x1948]);
//   return 0x0042BE00(a1, (uint8_t)[this+0x1958])        (every helper is thiscall on the stream, RET 4 / 8; the 1-dword values are pushed as raw dwords)
//
//   uint32_t __thiscall FUN_00413e30(void* this, void* a1);   // RET 4
//   EAX AT THE RET: the result of the last helper call 0x0042BE00 (lab mock: a random full EAX).
//   No globals. Direct calls via h2::callThis (the helpers read ECX and the stack on entry; the original's EDX is loaded from the field right before each push and never carried across a call). receiver unknown slot 2 (stream, pops 1).
// Verified in the function lab (tests/lab/FUN_00413e30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00413e30(void* self, void* /*edx*/, void* a1) {
    h2::vcall<uint32_t>(a1, 2, 2u);
    h2::callThis<uint32_t>(0x0042BE40, a1, h2::rd<uint32_t>(self, 0x0C), h2::rd<uint32_t>(self, 0x10));
    h2::callThis<uint32_t>(0x0042BE40, a1, h2::rd<uint32_t>(self, 0x04), h2::rd<uint32_t>(self, 0x08));
    static const uint32_t offs[14] = {0x14, 0x18, 0x1C, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x50, 0x1948};
    for (uint32_t k = 0; k < 14; ++k) h2::callThis<uint32_t>(0x0042BDC0, a1, h2::rd<uint32_t>(self, offs[k]));
    return h2::callThis<uint32_t>(0x0042BE00, a1, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x1958)));
}

} // namespace h2::impl
