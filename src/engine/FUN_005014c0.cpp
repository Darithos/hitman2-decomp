// FUN_005014c0 -- 0x005014C0 -- CLevelControl63 vtable slot 27 (vtable 0x006566D0, the same vtable the constructor wrapper FUN_00501d20 stores; Init2-style mission-load initialiser): run the base
// initialiser 0x00506310 on this, fetch the global-com object (0x00422260 on [g_pSysInterface]+0x98), make one slot-8 virtual call on it with the two .data string addresses
// (0x0068C708, 0x0068D5D8), run 0x00501520 on this, then clear this+0x261, +0x26E, +0x26F, +0x270 (bytes) and +0x262, +0x266 (dwords). Returns 0.
//
//   uint32_t __thiscall FUN_005014c0(void* this);        // plain RET, no stack argument; EAX = 0 (`xor eax,eax` after the last call; the call results are dead)
//
//   0x00506310(this);                              // __thiscall, no stack argument, plain RET
//   o = 0x00422260(eng);                           // eng = [[0x006A8C64]+0x98]; `mov eax,[0x006A8C84] ; ret`, reads no ECX
//   o.vf8(0x0068C708, 0x0068D5D8);                 // call [vt+0x20]: two stack arguments (pushed 0x0068D5D8 first); result dead
//   0x00501520(this);                              // __thiscall, no stack argument, plain RET; result dead
//   byte[this+0x261] = byte[this+0x26E] = byte[this+0x26F] = byte[this+0x270] = 0; dword[this+0x262] = dword[this+0x266] = 0;
//
// The slot-8 target arity (RET 8) follows the pushes of the original (receiver = a loaded pointer: any class; see the limits in the report). Verified in the function lab
// (tests/lab/FUN_005014c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005014c0(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00506310, self);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422260, eng)));
    h2::vcall<uint32_t>(o, 8, h2::gaddr(0x0068C708), h2::gaddr(0x0068D5D8));
    h2::callThis<uint32_t>(0x00501520, self);
    h2::wr<uint8_t>(self, 0x261, 0);
    h2::wr<uint8_t>(self, 0x26E, 0);
    h2::wr<uint8_t>(self, 0x26F, 0);
    h2::wr<uint8_t>(self, 0x270, 0);
    h2::wr<uint32_t>(self, 0x262, 0);
    h2::wr<uint32_t>(self, 0x266, 0);
    return 0u;
}

} // namespace h2::impl
