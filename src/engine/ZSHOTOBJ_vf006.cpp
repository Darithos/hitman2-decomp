// ZSHOTOBJ vtable slot 6 -- 0x00487C30 -- read the shot object from a load stream: base part (ZGEOM), then five 4-byte fields; clears +0x38 / +0x3C.
//
//   uint32_t __thiscall ZSHOTOBJ_vf006(ZSHOTOBJ* this, ZLoadGame* stream);       // RET 4; EAX = 1 (the full register: `xor eax,eax` ... `mov al,1`)
//
// 0x0043BC30(this, stream)                       (ZGEOM_vf006, __thiscall, RET 4; result ignored)
// stream.vf6(this + 0x20, 4)                     (vtable slot 6 = `call [eax+0x18]`: (pointer, byte count), the callee pops both; the stream's vtable pointer is RE-READ before every call)
// stream.vf6(this + 0x24, 4)
// stream.vf6(this + 0x2C, 4)
// stream.vf6(this + 0x30, 4)
// stream.vf6(this + 0x34, 4)
// dword [this + 0x38] = 0 ; dword [this + 0x3C] = 0            (AFTER the calls: whatever the stream wrote there is overwritten)
// return 1                                       (`xor eax,eax` just before the stores sets all of EAX to 0 and `mov al,1` makes it exactly 1; every virtual call result is dead)
// Verified in the function lab (tests/lab/ZSHOTOBJ_vf006.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSHOTOBJ_vf006(void* self, void* /*edx*/, void* stream) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0043BC30, self, stream);
    h2::vcall<uint32_t>(stream, 6, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o + 0x20)), 4u);
    h2::vcall<uint32_t>(stream, 6, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o + 0x24)), 4u);
    h2::vcall<uint32_t>(stream, 6, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o + 0x2C)), 4u);
    h2::vcall<uint32_t>(stream, 6, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o + 0x30)), 4u);
    h2::vcall<uint32_t>(stream, 6, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o + 0x34)), 4u);
    wr<uint32_t>(self, 0x38, 0u);
    wr<uint32_t>(self, 0x3C, 0u);
    return 1u;
}

} // namespace h2::impl
