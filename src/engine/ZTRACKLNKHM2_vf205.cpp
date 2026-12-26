// ZTRACKLNKHM2 vtable slot 205 -- 0x0050B230 -- load the animation handles: run the ZLNKWHANDS base, then resolve twelve animation names through this.vf206 and store the results.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf205(ZTRACKLNKHM2* this);                     // plain RET (no stack args); EAX = the LAST vf206 result (NOT void)
//
// callThis(0x00483EE0, this);                              // ZLNKWHANDS_vf205 (__thiscall, no stack args); result overwritten
// for each (name, off):  r = this.vf206(name);  this->off = r;     // slot 206 = [eax+0x338], 1 stack arg (the name pointer); the vtable is re-read for every call
//     "_reload_shotgun" (0x00687AB0) -> +0x279     "PickUp_Floor_Left" (0x0068E1CC) -> +0x235     "PickUp_Floor_Right" (0x0068E1B8) -> +0x239
//     "Punch_Hand_Left_01" (0x0068E1A4) -> +0x77B   "Punch_Hand_Right_01" (0x0068E190) -> +0x77F   "Punch_Rifle_01" (0x0068E180) -> +0x783
//     "Punch_Rifle_02" (0x0068E170) -> +0x787       "Ub_Carry_Tray" (0x0068E160) -> +0x78B         "Ub_hold_box" (0x0068E154) -> +0x78F
//     "Ub_Hold_Pizza" (0x0068E144) -> +0x793        "Die_Forward" (0x0068E138) -> +0x797           "Die_Backward" (0x0068E128) -> +0x79B
// return r;                                                // EAX at the RET = the last result (stored to +0x79B by `mov [esi+0x79b],eax`)
//
// EAX AT THE RET: the result of the last vf206 call. The receiver is `this` (class ZTRACKLNKHM2, a leaf: no subclass in data/vtables_raw.json). Its slot 206 target is 0x00471680 =
// `mov eax,[ecx]; jmp [eax+0x208]` (ZIKLNKOBJ_vf206, a thunk to slot 130): it overwrites EAX in its FIRST instruction, so nothing of the caller's EAX (the original has the vtable pointer or the
// previous result there) can reach the real target, and the plain pass-through of the vcall result is exact whatever slot 130 does. The leaky slot-206 methods of other classes (0x0044EF30,
// 0x0047E180, 0x00484B70, 0x004C0150) can never be the receiver here.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf205.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTRACKLNKHM2_vf205(void* self, void* /*edx*/) {
    struct Entry { uint32_t name; uint16_t off; };
    static const Entry kTable[] = {
        {0x00687AB0u, 0x279}, {0x0068E1CCu, 0x235}, {0x0068E1B8u, 0x239}, {0x0068E1A4u, 0x77B},
        {0x0068E190u, 0x77F}, {0x0068E180u, 0x783}, {0x0068E170u, 0x787}, {0x0068E160u, 0x78B},
        {0x0068E154u, 0x78F}, {0x0068E144u, 0x793}, {0x0068E138u, 0x797}, {0x0068E128u, 0x79B},
    };
    h2::callThis<uint32_t>(0x00483EE0, self);
    uint32_t r = 0;
    for (unsigned i = 0; i < sizeof kTable / sizeof kTable[0]; ++i) {
        r = h2::vcall<uint32_t>(self, 206, kTable[i].name);
        wr<uint32_t>(self, kTable[i].off, r);
    }
    return r;
}

} // namespace h2::impl
