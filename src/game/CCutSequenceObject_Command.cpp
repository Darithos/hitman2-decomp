// CCutSequenceObject_Command -- 0x00493DE0 -- cut-sequence object command handler: look up a message id through the engine object (0x004206E0 on g_pSysInterface+0x98, 4 arguments) and
// when it equals the low word of `a` and *p equals this+0x72, replace *p by this+0x76.
//
//   uint32_t __thiscall CCutSequenceObject_Command(void* this, uint32_t a, uint32_t* p);    // RET 8; EAX = 0 (xor eax,eax) on every path
//
//   id = 0x004206E0(sys->0x98, 0x00688854, 0, 0x006886C0, 0x8BA);      // __thiscall, RET 0x10 (4 stack args); only AX of the result is used
//   if ((uint16_t)a == (uint16_t)id && *p == [this+0x72]) *p = [this+0x76];
//   return 0;
//
// Callee-EAX: the result of 0x004206E0 is only compared in AX, never returned. Global read: 0x006A8C64 (pointer, once). The strings 0x00688854 / 0x006886C0 are passed as addresses.
// Verified in the function lab (tests/lab/CCutSequenceObject_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceObject_Command(void* self, void* /*edx*/, uint32_t a, uint32_t* p) {
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, helper, reinterpret_cast<uint32_t>(h2::gaddr(0x00688854)), 0u, reinterpret_cast<uint32_t>(h2::gaddr(0x006886C0)), 0x8BAu);
    if (static_cast<uint16_t>(a) == static_cast<uint16_t>(id)) {
        const uint32_t cur = *p;
        if (cur == h2::rd<uint32_t>(self, 0x72)) *p = h2::rd<uint32_t>(self, 0x76);
    }
    return 0u;
}

} // namespace h2::impl
