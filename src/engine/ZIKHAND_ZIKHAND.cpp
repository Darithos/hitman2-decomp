// ZIKHAND_ZIKHAND -- 0x0047FF60 -- ZIKHAND::ZIKHAND(int kind, ...) (zlnkwhands.cpp; constructor, RET 8: the first stack argument is the hand kind, the second is passed to the base constructor
// 0x0046F990 on the embedded sub-object at this+4): initialise the sub-object, store the vtable 0x0064ADEC, clear this+0x62 / 0x5A, set this+0x5E (-4.0f for kind 0x11, else 0), register the
// matching message with RegisterZMsg (kind 0x11: "0x0068787C", line 0x13; others: "0x00687860", line 0x16; both with file 0x00687898 and a 0 argument) into the word this+0x66, store the kind at
// this+0x56 and clear this+0x51 (an unaligned dword) / this+0x55.
//
//   uint32_t __thiscall ZIKHAND_ZIKHAND(void* this, uint32_t kind, uint32_t arg);      // RET 8; EAX = this (`mov eax,esi`)
//
//   0x0046F990(this+4, arg);                                         // base-part constructor, thiscall RET 4
//   [this] = 0x0064ADEC;  [this+0x62] = 0;  [this+0x5A] = 0;
//   if (kind == 0x11) { [this+0x5E] = 0xC0800000; m = 0x004206E0([[g_pSysInterface]+0x98], 0x0068787C, 0, 0x00687898, 0x13); }
//   else              { [this+0x5E] = 0;          m = 0x004206E0([[g_pSysInterface]+0x98], 0x00687860, 0, 0x00687898, 0x16); }
//   [this+0x56] = kind;  word[this+0x66] = AX(m);  dword[this+0x51] = 0;  byte[this+0x55] = 0;  return this;
//
// Callees (RET n read from their asm): 0x0046F990 RET 4, 0x004206E0 RET 0x10. The result of RegisterZMsg only feeds the word store (AX), so no preload thunk; the global is read once, in the branch.
// Verified in the function lab (tests/lab/ZIKHAND_ZIKHAND.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZIKHAND_ZIKHAND(void* self, void* /*edx*/, uint32_t kind, uint32_t arg) {
    h2::callThis<uint32_t>(0x0046F990, static_cast<const uint8_t*>(self) + 4, arg);
    h2::wr<uint32_t>(self, 0, 0x0064ADECu);
    h2::wr<uint32_t>(self, 0x62, 0);
    h2::wr<uint32_t>(self, 0x5A, 0);
    uint32_t m;
    if (kind == 0x11u) {
        h2::wr<uint32_t>(self, 0x5E, 0xC0800000u);
        m = h2::callThis<uint32_t>(0x004206E0, h2::rdp(h2::gp(0x006A8C64), 0x98), 0x0068787Cu, 0u, 0x00687898u, 0x13u);
    } else {
        h2::wr<uint32_t>(self, 0x5E, 0);
        m = h2::callThis<uint32_t>(0x004206E0, h2::rdp(h2::gp(0x006A8C64), 0x98), 0x00687860u, 0u, 0x00687898u, 0x16u);
    }
    h2::wr<uint32_t>(self, 0x56, kind);
    h2::wr<uint16_t>(self, 0x66, static_cast<uint16_t>(m));
    h2::wr<uint32_t>(self, 0x51, 0);
    h2::wr<uint8_t>(self, 0x55, 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
