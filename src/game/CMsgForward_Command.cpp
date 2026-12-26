// CMsgForward_Command -- 0x004880D0 -- forwards a command to the target object of a message-forward event (action.cpp).
//
//   uint32_t __thiscall CMsgForward_Command(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = 0 on every path (xor eax,eax before the ret)
//
// if (!([this+0x08] & 1)) {
//     target = 0x00424330([g_pSysInterface+0x98], [this+0x72]);       // __thiscall, 1 stack arg (GeomRefToPtr, as in ZItem_vf177)
//     if (target != 0 && [this+0x6E] != target) {                      // [this+0x6E] re-read after the call
//         word id = [this+0x76];
//         if (id == 0 || id == (uint16)a1) [this+0x6E]->vf[0x120/4 = 72](target, a1, a2);   // receiver = the object loaded from this+0x6E, 3 stack args, result ignored
//     }
// }
// return 0;
// Global read: g_pSysInterface 0x006A8C64 (pointer, unchecked). The slot number is only the call displacement (the receiver's class is not known here).
// Verified in tests/lab/CMsgForward_Command.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CMsgForward_Command(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    if ((h2::rd<uint8_t>(self, 0x08) & 1) != 0) return 0u;
    const uint32_t ref = h2::rd<uint32_t>(self, 0x72);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t target = h2::callThis<uint32_t>(0x00424330, helper, ref);
    if (target == 0u) return 0u;
    void* const recv = h2::rdp(self, 0x6E);
    if (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(recv)) == target) return 0u;
    const uint16_t id = h2::rd<uint16_t>(self, 0x76);
    if (id != 0 && id != static_cast<uint16_t>(a1)) return 0u;
    h2::vcall<uint32_t>(recv, 72, target, a1, a2);
    return 0u;
}

} // namespace h2::impl
