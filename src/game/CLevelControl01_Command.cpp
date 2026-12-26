// CLevelControl01_Command -- 0x004F9660 -- c0_1.cpp: CLevelControl01::Command(cmd, param): geom = GeomRefToPtr([this+0x94]) (0x00424330 on
// [g_pSysInterface+0x98]); registers the message 0x00687324 (id 0xA6, result unused), then compares the LOW WORD of cmd (`cmp di,ax`) with the ids
// RegisterZMsg(name, 0, 0x0068C730, line) (0x004206E0) returns for 0x0068C850 (0xA7): 0x00507D10(0x0068C838); 0x0068C830 (0xAD): [geom+0x1144] =
// GeomRefToPtr(param), geom->vf209() (+0x344); 0x0068C820 (0xB4): o = [this+0x6E]->vf58(0x00680E38) (+0xE8), when o: 0x0048A960(o) (clears bit 0 of
// [o+0x84]); 0x0068C80C (0xBF): this->vf49() (+0xC4). Every path ends with the base CLevelControl::Command 0x005063E0(cmd, param) and returns its
// EAX (0x005063E0 ends in `xor eax,eax` on every exit: all of EAX written).
//
//   uint32_t __thiscall CLevelControl01::Command(uint32_t cmd, uint32_t param);   // RET 8
//
// Convention from the asm: ECX = this (moved to ESI), two stack arguments, RET 8. Mock arities from the callees' RET n: 0x00424330 (thiscall, 1 arg,
// tail jump), 0x004206E0 (thiscall, RET 16), 0x00507D10 (RET 4; reads no ECX itself, ECX = this is passed like the original), 0x005063E0 (thiscall,
// RET 8), 0x0048A960 (thiscall, RET). Slots: geom slot 209 (+0x344): geom has the ZHITMAN2 field +0x1144; ZHITMAN2's slot 209 = 0x0045C180 (RET 0,
// data/vtables_raw.json) (the mixed-pop candidates ZScrollbar / ZBUTTON are UI classes, not plausible here); receiver unknown slot 58 ([this+0x6E], 1
// arg) and 49 (this, 0 args). Global 0x006A8C64 (pointer, read before each engine call, 7 reads).
// Verified in the function lab (tests/lab/CLevelControl01_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
void* LC01_Edb() { return rdp(h2::gp(0x006A8C64), 0x98); }
uint32_t LC01_Msg(uintptr_t name, uint32_t line) { return h2::callThis<uint32_t>(0x004206E0, LC01_Edb(), h2::gaddr(name), 0u, h2::gaddr(0x0068C730), line); }
} // namespace

uint32_t __fastcall CLevelControl01_Command(void* self, void* /*edx*/, uint32_t cmd, uint32_t param) {
    const uint32_t ref = rd<uint32_t>(self, 0x94);
    void* geom = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, LC01_Edb(), ref)));
    LC01_Msg(0x00687324, 0xA6);
    const uint16_t c = static_cast<uint16_t>(cmd);
    if (c == static_cast<uint16_t>(LC01_Msg(0x0068C850, 0xA7))) {
        h2::callThis<uint32_t>(0x00507D10, self, h2::gaddr(0x0068C838));
    } else if (c == static_cast<uint16_t>(LC01_Msg(0x0068C830, 0xAD))) {
        wr<uint32_t>(geom, 0x1144, h2::callThis<uint32_t>(0x00424330, LC01_Edb(), param));
        h2::vcall<uint32_t>(geom, 209);
    } else if (c == static_cast<uint16_t>(LC01_Msg(0x0068C820, 0xB4))) {
        void* o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(rdp(self, 0x6E), 58, h2::gaddr(0x00680E38))));
        if (o != nullptr) h2::callThis<uint32_t>(0x0048A960, o);
    } else if (c == static_cast<uint16_t>(LC01_Msg(0x0068C80C, 0xBF))) {
        h2::vcall<uint32_t>(self, 49);
    }
    return h2::callThis<uint32_t>(0x005063E0, self, cmd, param);
}

} // namespace h2::impl
