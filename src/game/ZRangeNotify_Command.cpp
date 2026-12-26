// ZRangeNotify_Command -- 0x004A01A0 -- (rangenotify.cpp; vtable-only, referenced from data at 0x0064D0E4) script command dispatcher: the low word of the command id selects
// one of three handlers, each called with the command's argument, with the busy flag at this+0xA1 set around the dispatch.
//
//   uint32_t __thiscall ZRangeNotify_Command(void* this, uint32_t id, uint32_t arg);   // RET 8; EAX = 0 (xor eax,eax) on every path
//
//   [this+0xA1] = 1  (byte);
//   if ((uint16)id == [this+0x9A] (word)) { 0x004A06C0(this, arg); [this+0xA1] = 0; return 0; }
//   if ((uint16)id == [this+0x9C]) { 0x004A0740(this, arg); [this+0xA1] = 0; return 0; }
//   if ((uint16)id == [this+0x9E]) 0x004A07C0(this, arg);
//   [this+0xA1] = 0; return 0;
//
// The three handlers are __thiscall methods with ONE stack argument, RET 4 (read from their asm; ECX = this); their results are ignored. The 16-bit compares use `mov ax,[esp+4]`
// (the upper half of the id is never looked at). The flag byte is written BEFORE the first handler runs (the test mocks read it).
// Verified in the function lab (tests/lab/ZRangeNotify_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZRangeNotify_Command(void* self, void* /*edx*/, uint32_t id, uint32_t arg) {
    const uint16_t cmd = static_cast<uint16_t>(id);
    const bool m0 = (cmd == h2::rd<uint16_t>(self, 0x9A));
    h2::wr<uint8_t>(self, 0xA1, 1);
    if (m0) {
        h2::callThis<uint32_t>(0x004A06C0, self, arg);
        h2::wr<uint8_t>(self, 0xA1, 0);
        return 0u;
    }
    if (cmd == h2::rd<uint16_t>(self, 0x9C)) {
        h2::callThis<uint32_t>(0x004A0740, self, arg);
        h2::wr<uint8_t>(self, 0xA1, 0);
        return 0u;
    }
    if (cmd == h2::rd<uint16_t>(self, 0x9E)) h2::callThis<uint32_t>(0x004A07C0, self, arg);
    h2::wr<uint8_t>(self, 0xA1, 0);
    return 0u;
}

} // namespace h2::impl
