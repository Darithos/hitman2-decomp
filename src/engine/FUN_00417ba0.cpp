// FUN_00417ba0 -- 0x00417BA0 -- sysinterfaceps2.cpp method: shuts the interface down (a sequence of calls on `this` and its sub-object at this+0x1E0B), then clears three fields.
//
//   uint32_t __thiscall FUN_00417ba0(void* this);        // plain RET, no stack argument; EAX = 0 in full (`xor eax,eax` before the stores, nothing after changes EAX)
//
//   0x00416520(this);                                          // thiscall, no argument (the callee reads no ECX itself: ECX is passed on as in the original)
//   this->vtable[76]([0x006A8C7C]);                            // vtable offset 0x130, ONE argument = the value of the global
//   [this+0x54] = 1;
//   this->vtable[12]();                                        // offset 0x30, no argument (vtable re-read from [this])
//   0x00421C30([this+0x98]);                                   // thiscall, no argument
//   sub = [this+0x1E0B]; sub->vtable[4]();                     // offset 0x10, no argument, receiver = the object at this+0x1E0B
//   0x00417880(this, &g_6A8C80);  0x00417880(this, &g_6A8C7C); // thiscall, RET 4, the argument is the ADDRESS of the global (twice, two different globals)
//   this->vtable[7](1);                                        // offset 0x1C
//   this->vtable[16]([this+0x1E0B]);                           // offset 0x40, ONE argument = the sub-object pointer (re-read from memory after the previous calls)
//   [this+0x1E0B] = 0; [this+0x1897] = 0 (byte); [this+0x1FAE] = 1 (byte);
//   return 0;
//
// Vtable slots: the stored vtable address of this class is not visible in this function (the constructors store it elsewhere): slots are (offset / 4), `receiver unknown slot N` for slots
// 76, 12, 4 (sub-object), 7 and 16. Mixed-pop check: every virtual call's pushes (1, 0, 0, 1, 1) are the ones the same call pops in the original; nothing is left over for a later call.
// Global read: 0x006A8C7C (dword); only the ADDRESSES of 0x006A8C80 / 0x006A8C7C are passed on the second pair of calls.
// Verified in the function lab (tests/lab/FUN_00417ba0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00417ba0(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00416520, self);
    h2::vcall<uint32_t>(self, 76, h2::g<uint32_t>(0x006A8C7C));
    h2::wr<uint8_t>(self, 0x54, 1);
    h2::vcall<uint32_t>(self, 12);
    h2::callThis<uint32_t>(0x00421C30, h2::rdp(self, 0x98));
    h2::vcall<uint32_t>(h2::rdp(self, 0x1E0B), 4);
    h2::callThis<uint32_t>(0x00417880, self, h2::gaddr(0x006A8C80));
    h2::callThis<uint32_t>(0x00417880, self, h2::gaddr(0x006A8C7C));
    h2::vcall<uint32_t>(self, 7, 1u);
    h2::vcall<uint32_t>(self, 16, h2::rdp(self, 0x1E0B));
    h2::wr<uint32_t>(self, 0x1E0B, 0u);
    h2::wr<uint8_t>(self, 0x1897, 0);
    h2::wr<uint8_t>(self, 0x1FAE, 1);
    return 0u;
}

} // namespace h2::impl
