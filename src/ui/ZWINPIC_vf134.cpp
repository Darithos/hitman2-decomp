// ZWINPIC vtable slot 134 -- 0x004C46E0 -- save: write five fields of this to the save stream.
//
//   uint32_t __thiscall ZWINPIC_vf134(ZWINPIC* this, ZSaveGame* stream);     // RET 4; EAX = the result of the LAST stream call (stream vf9)
//
// callThis(0x0042BDC0, stream, this+0x34)     (ZSaveGame::operator<<(int): __thiscall, RET 4, results ignored)
// callThis(0x0042BDC0, stream, this+0x38)
// stream.vf9(this+0x30);  stream.vf9(this+0x3C);  return stream.vf9(this+0x40);       (slot 9 = vtable displacement 0x24, 1 stack argument, RET 4)
// Every field is read right before its call (a callee may change them). Nothing is written to `this`.
// Verified in the function lab (tests/lab/ZWINPIC_vf134.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINPIC_vf134(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x34));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x38));
    h2::vcall<uint32_t>(stream, 9, rd<uint32_t>(self, 0x30));
    h2::vcall<uint32_t>(stream, 9, rd<uint32_t>(self, 0x3C));
    return h2::vcall<uint32_t>(stream, 9, rd<uint32_t>(self, 0x40));
}

} // namespace h2::impl
