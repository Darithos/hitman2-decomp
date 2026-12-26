// CBriefingMenu_ReadInputs -- 0x0052DFD0 -- briefingmenu.cpp, CBriefingMenu::ReadInputs(DBREAD&): reads the briefing menu's inputs from a database record
// reader and registers its six messages.
//
//   uint32_t __thiscall CBriefingMenu_ReadInputs(CBriefingMenu* this, DBREAD* db);   // RET 4
//
//   for (i = 0; i < 6; ++i) { strcpy(this + 0x15C + 0x80 * i, (char*)db); this[0x5EC + 4 * i] = (unsigned)db; }
//   strcpy((char*)0x006AFDE0 /*global buffer*/, (char*)db);
//   this[0x67A] (byte) = (int)db != 0;
//   strcpy(this + 0x55C, (char*)db);
//   this[0x67B] (byte) = ((*db->block & 0x3F) == 3) ? (int)db != 0 : 0;
//   this[0x158] = 0; this[0x67D] = 1; this[0x67E] = 0;
//   six word fields = RegisterZMsg(engine, name, 0, 0x0069094C, 0x38 .. 0x3D)    (0x004206E0, thiscall RET 16 on [g_pSysInterface+0x98], re-read each time)
//   this[0x12C] = 0;
//
// DBREAD casts: 0x005C1630 = operator char* (thiscall, RET 0: returns the string), 0x005C1430 = operator unsigned int, 0x005C1330 = operator int.
// The strcpy calls are inlined byte loops in the original (`mov cl,[eax] ; inc eax ; mov [edx],cl ; inc edx ; test cl,cl ; jnz`): written as loops here; the
// global buffer 0x006AFDE0 is written through h2::gset one byte at a time, as the original does.
// The type byte test: the original does `movsx edx,al ; cmp edx,0xFF ; jz` before `and al,0x3F`; a sign-extended byte is never 0xFF, so the AND always runs
// (the jz at 0x0052E077 is never taken; every instruction still executes).
// EAX AT THE RET: the full result of the sixth 0x004206E0 call (only its AX is stored; 0x004206E0 writes all of EAX on every path, audit_callee_eax: not leaky,
// see src/ui/ZWINPIC_vf181.cpp).
// Alignment filler inside the size, executed by the original and not reproduced: pad 0x0052DFEF(1 byte nop), 0x0052DFF9(7 bytes lea esp,[esp]),
// 0x0052E05D(3 bytes lea ecx,[ecx]).
// Verified in the function lab (tests/lab/CBriefingMenu_ReadInputs.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
void CBriefingMenu_ReadInputs_Copy(uint8_t* dst, const uint8_t* src) {
    uint8_t ch;
    do {
        ch = *src++;
        *dst++ = ch;
    } while (ch != 0);
}
uint32_t CBriefingMenu_ReadInputs_Reg(uintptr_t name, uint32_t id) {
    void* engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x004206E0, engine, h2::gaddr(name), 0u, h2::gaddr(0x0069094C), id);
}
} // namespace

uint32_t __fastcall CBriefingMenu_ReadInputs(void* self, void* /*edx*/, void* db) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    for (uint32_t i = 0; i < 6; ++i) {
        const uint8_t* s = h2::callThis<const uint8_t*>(0x005C1630, db);
        CBriefingMenu_ReadInputs_Copy(t + 0x15C + 0x80 * i, s);
        h2::wr<uint32_t>(t, 0x5EC + 4 * i, h2::callThis<uint32_t>(0x005C1430, db));
    }
    const uint8_t* s = h2::callThis<const uint8_t*>(0x005C1630, db);
    for (uintptr_t a = 0x006AFDE0;; ++a) {
        const uint8_t ch = *s++;
        h2::gset<uint8_t>(a, ch);
        if (ch == 0) break;
    }
    h2::wr<uint8_t>(t, 0x67A, h2::callThis<uint32_t>(0x005C1330, db) != 0 ? 1 : 0);
    CBriefingMenu_ReadInputs_Copy(t + 0x55C, h2::callThis<const uint8_t*>(0x005C1630, db));
    uint8_t type = *static_cast<const uint8_t*>(h2::rdp(db, 0));
    if (static_cast<int32_t>(static_cast<int8_t>(type)) != 0xFF) type &= 0x3F;
    if (type == 3) h2::wr<uint8_t>(t, 0x67B, h2::callThis<uint32_t>(0x005C1330, db) != 0 ? 1 : 0);
    else h2::wr<uint8_t>(t, 0x67B, 0);
    h2::wr<uint32_t>(t, 0x158, 0);
    h2::wr<uint8_t>(t, 0x67D, 1);
    h2::wr<uint8_t>(t, 0x67E, 0);
    h2::wr<uint16_t>(t, 0x604, static_cast<uint16_t>(CBriefingMenu_ReadInputs_Reg(0x0068DF70, 0x38)));
    h2::wr<uint16_t>(t, 0x608, static_cast<uint16_t>(CBriefingMenu_ReadInputs_Reg(0x0069093C, 0x39)));
    h2::wr<uint16_t>(t, 0x606, static_cast<uint16_t>(CBriefingMenu_ReadInputs_Reg(0x0069092C, 0x3A)));
    h2::wr<uint16_t>(t, 0x60A, static_cast<uint16_t>(CBriefingMenu_ReadInputs_Reg(0x00690914, 0x3B)));
    h2::wr<uint16_t>(t, 0x60C, static_cast<uint16_t>(CBriefingMenu_ReadInputs_Reg(0x00686A4C, 0x3C)));
    const uint32_t r = CBriefingMenu_ReadInputs_Reg(0x00690900, 0x3D);
    h2::wr<uint32_t>(t, 0x12C, 0);
    h2::wr<uint16_t>(t, 0x60E, static_cast<uint16_t>(r));
    return r;
}

} // namespace h2::impl
