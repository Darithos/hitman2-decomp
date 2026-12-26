// COptionsMenu_ReadInput -- 0x0054F1E0 -- COptionsMenu::ReadInput(DBREAD& r) (source file optionsmenu.cpp): read three values from the stream into this+0x9C, +0xA0, +0xA4. Returns the last one.
//
//   uint32_t __thiscall COptionsMenu_ReadInput(void* this, void* r);   // RET 4; EAX = the third value read (all of EAX, see below)
//
//   [this+0x9C] = 0x005C1430(r);             // DBREAD::operator uint(): __thiscall (ECX = r, `mov ecx,edi`), no stack argument (plain RET), result in EAX
//   [this+0xA0] = 0x005C1430(r);
//   [this+0xA4] = 0x005C1430(r);  return that value;     // `mov [esi+0xA4],eax` leaves EAX untouched: EAX = the third call's result
//
// The PS2 twin reads into +0xA4/+0xA8/+0xAC (another build, other offsets): the PC asm wins.
// Callee-EAX: 0x005C1430 opens with `xor eax,eax ; mov al,[esi]` and every path ends with `mov eax,edx`: EAX is written in full, no preload needed.
// Direct callers: COptionsMenu::Init 0x0054F1C6 and COptionsMenu::Load2 0x0054F22B (both in this wave).
// Verified in the function lab (tests/lab/COptionsMenu_ReadInput.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall COptionsMenu_ReadInput(void* self, void* /*edx*/, void* r) {
    h2::wr<uint32_t>(self, 0x9C, h2::callThis<uint32_t>(0x005C1430, r));
    h2::wr<uint32_t>(self, 0xA0, h2::callThis<uint32_t>(0x005C1430, r));
    const uint32_t v = h2::callThis<uint32_t>(0x005C1430, r);
    h2::wr<uint32_t>(self, 0xA4, v);
    return v;
}

} // namespace h2::impl
