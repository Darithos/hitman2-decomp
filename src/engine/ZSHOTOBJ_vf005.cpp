// ZSHOTOBJ vtable slot 5 -- 0x00487BD0 -- write the shot object to a save stream: base part (ZGEOM), then five 4-byte fields.
//
//   uint32_t __thiscall ZSHOTOBJ_vf005(ZSHOTOBJ* this, ZSaveGame* stream);       // RET 4; EAX = (result of the last stream.vf4 call & 0xFFFFFF00) | 1
//
// 0x0043BBF0(this, stream)                       (ZGEOM_vf005, __thiscall, RET 4; result ignored)
// stream.vf4(this + 0x20, 4)                     (vtable slot 4 = `call [edx+0x10]`: (pointer, byte count), the callee pops both; the stream's vtable pointer is RE-READ before every call)
// stream.vf4(this + 0x24, 4)
// stream.vf4(this + 0x2C, 4)
// stream.vf4(this + 0x30, 4)
// r = stream.vf4(this + 0x34, 4)
// return (r & 0xFFFFFF00) | 1                    (`mov al,1`: only AL is written, the upper bytes are those of the last virtual call's EAX; a uint32_t, not a bool)
//
// Callee EAX audit: the stream is a ZSaveGame, whose slot 4 is 0x0042AE50 -> 0x0042AAD0 (every path writes EAX, single `ret 8` preceded by `mov eax,edx`; see the ZSaveGame_Add waiver
// in data/callee_eax_waivers.json), so r never depends on the EAX at the call and a plain virtual call is exact.
// Verified in the function lab (tests/lab/ZSHOTOBJ_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSHOTOBJ_vf005(void* self, void* /*edx*/, void* stream) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    h2::vcall<uint32_t>(stream, 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o + 0x20)), 4u);
    h2::vcall<uint32_t>(stream, 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o + 0x24)), 4u);
    h2::vcall<uint32_t>(stream, 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o + 0x2C)), 4u);
    h2::vcall<uint32_t>(stream, 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o + 0x30)), 4u);
    const uint32_t r = h2::vcall<uint32_t>(stream, 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o + 0x34)), 4u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
