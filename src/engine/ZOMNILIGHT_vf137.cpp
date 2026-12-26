// ZOMNILIGHT vtable slot 137 -- 0x00443720 -- refresh the light: ask the mask object at g_pSysInterface->0x18A0->0x18 for the geometry data of this->0x8->0x68 (slot 22), patch one dword and write it back (slot 28), then vf131(1).
//
//   uint32_t __thiscall ZOMNILIGHT_vf137(ZOMNILIGHT* this, uint32_t a);       // RET 4; EAX = the result of this.vf131(1)
//
// this.vf139();                                                  // vtable +0x22C, no stack args, result ignored
// Y = [0x006A8C64]->0x18A0->0x18;                                // g_pSysInterface (global POINTER, used unchecked) -> an object -> a member object Y
// Y.vf22(this->0x8->0x68, buf);                                  // vtable +0x58, 2 stack args: (the dword at (this->0x8)+0x68, &buf); buf = the local frame, 0x2C bytes (`sub esp,0x2C`)
// buf[0x1C] = a;                                                 // the dword at frame offset 0x1C = `mov [esp+0x20],eax` with eax = the stack argument
// Y' = [0x006A8C64]->0x18A0->0x18;                               // the global, this->0x8 and its +0x68 are all RE-READ after the first call
// Y'.vf28(this->0x8->0x68, buf);                                 // vtable +0x70, same 2 stack args
// return this.vf131(1);                                          // vtable +0x20C, 1 stack arg; EAX = its result
// LOCALS (R2): the original reserves `sub esp,0x2C`; buf = the whole 0x2C-byte frame (the first callee may write all of it, the lab mock does).
// Callee-EAX: EAX is vf131's result (receiver = this: ZOMNILIGHT and its descendants; the audit finds no leaky slot-131 target in that hierarchy, so a plain call is exact). The vf139 / vf22 / vf28
// results are ignored.
// Global read: 0x006A8C64 (pointer, read twice). Verified in the function lab (tests/lab/ZOMNILIGHT_vf137.cpp): the vf22 mock re-points the global / this->0x8, so the re-reads are checked in position.
// Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZOMNILIGHT_vf137(void* self, void* /*edx*/, uint32_t a) {
    alignas(4) uint8_t buf[0x2C];
    h2::vcall<uint32_t>(self, 139);
    void* const y1 = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
    const uint32_t k1 = h2::rd<uint32_t>(h2::rdp(self, 0x8), 0x68);
    h2::vcall<uint32_t>(y1, 22, k1, static_cast<void*>(buf));
    h2::wr<uint32_t>(buf, 0x1C, a);
    void* const y2 = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
    const uint32_t k2 = h2::rd<uint32_t>(h2::rdp(self, 0x8), 0x68);
    h2::vcall<uint32_t>(y2, 28, k2, static_cast<void*>(buf));
    return h2::vcall<uint32_t>(self, 131, 1u);
}

} // namespace h2::impl
