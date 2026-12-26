// ZVertAnim_Command -- 0x004B8B70 -- ZVertAnim::Command(ushort id, void*) (zvertanim.cpp; vtable 0x0064EEE8 slot 13): handle the animation's script commands.
//
//   uint32_t __thiscall ZVertAnim_Command(void* this, uint32_t id, uint32_t unused);      // RET 8; EAX = 0 on every path (`xor eax,eax`)
//
//   switch ((uint16)id):
//     0x401:  if (byte[this+0x88] == 0) this->vf22(0x10);                                 // call [eax+0x58], 1 stack arg (vtable 0x0064EEE8 slot 22 = 0x0042C2B0, RET 4)
//             obj = [[g_pSysInterface+0x18A0]+0x18];  obj->vf44([[this+0x6E]+8], [this+0x74]);   // call [eax+0xB0], 2 stack args (the receiver is a loaded pointer; PS2 twin shows 2 args too)
//     0x400:  if (byte[this+0x88] == 0) this->vf23(0x10, 0);                              // call [eax+0x5C], 2 stack args (slot 23 = 0x0042C3A0, RET 8)
//     == word[this+0x72]:  this->vf22(0x10);
//             if (this+0x80 != g_pSysInterface+0x38) dword[this+0x80] = dword[g_pSysInterface+0x38];     // `cmp ecx,eax ; jz`: pointer compare of the two addresses, then a dword copy
//             [this+0x74] = 0;  this->vf11();                                             // call [eax+0x2C], no stack arg (slot 11 = 0x004B8C20, RET 0)
//   return 0;
//
// Receiver classes: this = ZVertAnim (vtable 0x0064EEE8; base 0x0064EE60 has the same slot targets for 22 / 23 apart from 11), slots 22 / 23 / 11 pop 1 / 2 / 0 (read from the targets' RET n);
// slot 44's receiver is the object two pointers below g_pSysInterface (class unknown, popped 8 by the PS2-visible shape: `receiver unknown slot 44`). All results are ignored (EAX is
// overwritten by `xor eax,eax`), so the callee-EAX rule does not apply. The global is read once on each path that uses it, as in the original.
// Verified in the function lab (tests/lab/ZVertAnim_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZVertAnim_Command(void* self, void* /*edx*/, uint32_t id, uint32_t /*unused*/) {
    const uint16_t w = static_cast<uint16_t>(id);
    if (w == 0x401u) {
        if (h2::rd<uint8_t>(self, 0x88) == 0) h2::vcall<uint32_t>(self, 22, 0x10u);
        const void* const obj = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
        const uint32_t b = h2::rd<uint32_t>(self, 0x74);
        const uint32_t a = h2::rd<uint32_t>(h2::rdp(self, 0x6E), 8);
        h2::vcall<uint32_t>(obj, 44, a, b);
        return 0u;
    }
    if (w == 0x400u) {
        if (h2::rd<uint8_t>(self, 0x88) == 0) h2::vcall<uint32_t>(self, 23, 0x10u, 0u);
        return 0u;
    }
    if (w == h2::rd<uint16_t>(self, 0x72)) {
        h2::vcall<uint32_t>(self, 22, 0x10u);
        const void* const sys = h2::gp(0x006A8C64);
        const uintptr_t src = reinterpret_cast<uintptr_t>(sys) + 0x38;
        const uintptr_t dst = reinterpret_cast<uintptr_t>(self) + 0x80;
        if (dst != src) h2::wr<uint32_t>(self, 0x80, h2::rd<uint32_t>(sys, 0x38));
        h2::wr<uint32_t>(self, 0x74, 0);
        h2::vcall<uint32_t>(self, 11);
    }
    return 0u;
}

} // namespace h2::impl
