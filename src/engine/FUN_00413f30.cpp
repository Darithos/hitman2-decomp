// FUN_00413f30 -- 0x00413F30 -- sysinputhaptics.cpp: LOAD-side serializer of a haptics settings record: puts the stream a1 into mode 2 and reads the fields of this one after the other through the stream helper functions.
//   a1->vf3(2) (+0xC, 1 arg);   0x0042BE60(a1, this+0x0C);  0x0042BE60(a1, this+0x04);   0x0042BDE0(a1, this + 0x14 / 0x18 / 0x1C / 0x24 / 0x28 / 0x2C / 0x30 / 0x34 / 0x38 / 0x3C / 0x40 / 0x44 / 0x50 / 0x1948);   return 0x0042BE20(a1, this+0x1958)
//   (every helper is thiscall on the stream with one pointer argument, RET 4)
//
//   uint32_t __thiscall FUN_00413f30(void* this, void* a1);   // RET 4
//   EAX AT THE RET: the result of the last helper call 0x0042BE20 (the real helper returns the stream; the lab mock returns a random full EAX).
//   No globals. Direct calls via h2::callThis (the helpers read ECX and the stack on entry; the original's EDX is rewritten by `lea edx,[edi+4]` before its only use). receiver unknown slot 3 (stream, pops 1).
// Verified in the function lab (tests/lab/FUN_00413f30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00413f30(void* self, void* /*edx*/, void* a1) {
    const uint32_t p = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::vcall<uint32_t>(a1, 3, 2u);
    h2::callThis<uint32_t>(0x0042BE60, a1, p + 0xC);
    h2::callThis<uint32_t>(0x0042BE60, a1, p + 0x4);
    h2::callThis<uint32_t>(0x0042BDE0, a1, p + 0x14);
    h2::callThis<uint32_t>(0x0042BDE0, a1, p + 0x18);
    h2::callThis<uint32_t>(0x0042BDE0, a1, p + 0x1C);
    h2::callThis<uint32_t>(0x0042BDE0, a1, p + 0x24);
    h2::callThis<uint32_t>(0x0042BDE0, a1, p + 0x28);
    h2::callThis<uint32_t>(0x0042BDE0, a1, p + 0x2C);
    h2::callThis<uint32_t>(0x0042BDE0, a1, p + 0x30);
    h2::callThis<uint32_t>(0x0042BDE0, a1, p + 0x34);
    h2::callThis<uint32_t>(0x0042BDE0, a1, p + 0x38);
    h2::callThis<uint32_t>(0x0042BDE0, a1, p + 0x3C);
    h2::callThis<uint32_t>(0x0042BDE0, a1, p + 0x40);
    h2::callThis<uint32_t>(0x0042BDE0, a1, p + 0x44);
    h2::callThis<uint32_t>(0x0042BDE0, a1, p + 0x50);
    h2::callThis<uint32_t>(0x0042BDE0, a1, p + 0x1948);
    return h2::callThis<uint32_t>(0x0042BE20, a1, p + 0x1958);
}

} // namespace h2::impl
