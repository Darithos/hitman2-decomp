// CRigidBody_Command -- 0x004E4C30 -- rigidbody.cpp (CRigidBody::Command): dispatches a script command id to the body's handlers: every handler whose registered id equals the command runs, in a fixed order.
//
//   uint32_t __thiscall CRigidBody_Command(void* this, uint32_t cmd, void* a2);   // RET 8; ECX = this (`mov esi,ecx`), two stack arguments; EAX = 0 (full: `xor eax,eax` before the return)
//
//   c = (uint16)cmd;                                                              // `mov di, word [esp+0x10]` : only the low word is compared
//   if (c == (uint16)[this+0x86]) (byte)[this+0x13A] = 1;   if (c == (uint16)[this+0x88]) (byte)[this+0x180] = 1;
//   if (c == (uint16)[this+0x76]) 0x004E5B50(ecx = this);                           // plain RET thiscall
//   if (c == (uint16)[this+0x78]) 0x004E5880(ecx = this, a2);                       // __thiscall RET 4
//   if (c == (uint16)[this+0x7A]) 0x004E5A70(ecx = this, a2);   if (c == (uint16)[this+0x7C]) 0x004E59B0(ecx = this, a2);       // RET 4 each
//   if (c == (uint16)[this+0x7E]) 0x004E5B50(ecx = this);       if (c == (uint16)[this+0x80]) 0x004E64F0(ecx = this, a2);       // RET 0 / RET 4
//   if (c == (uint16)[this+0x82]) this->slot33(a2);                                // 0x84 / 4, one stack argument; receiver = this (its class family unknown: the result is not used)
//   if (c == (uint16)[this+0x84]) { [this+0x163] = [a2]; [this+0x167] = [this+0x16B] = [a2+4]; }
//   if (c == (uint16)[this+0x8A]) [this+0x16F] = [a2];
//   return 0;
//
// Written as C++ (a chain of compares). EAX is `xor eax,eax` on every path, so no callee-EAX / partial-AL subtlety (the early `mov al,1` is only the stored byte value). EDX is not read after any call. receiver of
// the virtual call: `this` (class unknown: receiver unknown slot 33, one pop assumed). Direct callees: 0x004E5B50 (plain RET), 0x004E5880 / 0x004E5A70 / 0x004E59B0 / 0x004E64F0 (RET 4). area: game (as queued).
// Verified in the function lab (tests/lab/CRigidBody_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CRigidBody_Command(void* self, void* /*edx*/, uint32_t cmd, void* a2) {
    const uint16_t c = static_cast<uint16_t>(cmd);
    if (c == h2::rd<uint16_t>(self, 0x86)) h2::wr<uint8_t>(self, 0x13A, 1);
    if (c == h2::rd<uint16_t>(self, 0x88)) h2::wr<uint8_t>(self, 0x180, 1);
    if (c == h2::rd<uint16_t>(self, 0x76)) h2::callThis<uint32_t>(0x004E5B50, self);
    if (c == h2::rd<uint16_t>(self, 0x78)) h2::callThis<uint32_t>(0x004E5880, self, a2);
    if (c == h2::rd<uint16_t>(self, 0x7A)) h2::callThis<uint32_t>(0x004E5A70, self, a2);
    if (c == h2::rd<uint16_t>(self, 0x7C)) h2::callThis<uint32_t>(0x004E59B0, self, a2);
    if (c == h2::rd<uint16_t>(self, 0x7E)) h2::callThis<uint32_t>(0x004E5B50, self);
    if (c == h2::rd<uint16_t>(self, 0x80)) h2::callThis<uint32_t>(0x004E64F0, self, a2);
    if (c == h2::rd<uint16_t>(self, 0x82)) h2::vcall<uint32_t>(self, 33, a2);
    if (c == h2::rd<uint16_t>(self, 0x84)) {
        h2::wr<uint32_t>(self, 0x163, h2::rd<uint32_t>(a2, 0));
        const uint32_t e = h2::rd<uint32_t>(a2, 4);
        h2::wr<uint32_t>(self, 0x16B, e);
        h2::wr<uint32_t>(self, 0x167, e);
    }
    if (c == h2::rd<uint16_t>(self, 0x8A)) h2::wr<uint32_t>(self, 0x16F, h2::rd<uint32_t>(a2, 0));
    return 0u;
}

} // namespace h2::impl
