// FUN_004ab290 -- 0x004AB290 -- soundcontrol.cpp: Load(ZSaveGame&) of a sound-control class: clear flag bit 6 of [this+8], read fifteen dwords through 0x0042BDE0 with the destination ADDRESS (this+0x76 / 0x7A / 0x7E / 0x86 .. 0xA2 / 0xAA / 0xAE / 0xA6); the FIRST dword is read into the function's own argument slot (a stack cell) and copied to this+0x72 after the call (writes own arg slot: a C++ local here).
//
//   uint32_t __thiscall FUN_004ab290(void* this, void* stream);      // RET 4; EAX = (last stream-reader result & 0xFFFFFF00) | 1 (`mov al,1` after the last call)
//
// Every stream operator is __thiscall on the stream with one stack argument, RET 4, and writes all of EAX (no preload thunk needed); the fields sit at odd, packed offsets (h2::rd / h2::wr). The receiver of every call is the stream argument.
// Verified in the function lab (tests/lab/FUN_004ab290.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004ab290(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    auto rd = [&](uintptr_t fn, void* dst) { return h2::callThis<uint32_t>(fn, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dst))); };
    auto at = [&](uintptr_t off) -> void* { return static_cast<uint8_t*>(self) + off; };
    uint32_t tmp = 0;                                   // the original's own argument slot
    rd(0x0042BDE0, &tmp);
    h2::wr<uint32_t>(self, 0x72, tmp);
    rd(0x0042BDE0, at(0x76));
    rd(0x0042BDE0, at(0x7A));
    rd(0x0042BDE0, at(0x7E));
    rd(0x0042BDE0, at(0x86));
    rd(0x0042BDE0, at(0x8A));
    rd(0x0042BDE0, at(0x8E));
    rd(0x0042BDE0, at(0x92));
    rd(0x0042BDE0, at(0x96));
    rd(0x0042BDE0, at(0x9A));
    rd(0x0042BDE0, at(0x9E));
    rd(0x0042BDE0, at(0xA2));
    rd(0x0042BDE0, at(0xAA));
    rd(0x0042BDE0, at(0xAE));
    const uint32_t last = rd(0x0042BDE0, at(0xA6));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
