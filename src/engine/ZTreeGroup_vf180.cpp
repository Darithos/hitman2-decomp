// ZTreeGroup vtable slot 180 -- 0x004563D0 -- collect the tree-group nodes that a box query (centre arg3 + arg4, collector `S`) reports, and run 0x00455E00 on each; returns the OR of their AL results
// (plus the query's hit count in the upper bits of EAX).
//
//   uint32_t __thiscall ZTreeGroup_vf180(ZTreeGroup* this, void* a1, uint32_t a2, const float* a3, const float* a4, uint32_t a5, uint32_t a6, uint32_t a7);   // RET 0x1C
//
// if (bit 10 of this->+8->+0x3C is set) return this->+8 & 0xFFFFFF00;            // EAX = pointer with AL cleared
// owner = this.vf190();  if (owner == 0) return 0;
// The original's frame is ONE 0x2068-byte block (a __chkstk probe; the 3 saved registers sit BELOW it): offsets from the block start
//   +0x03 acc byte (OR of the AL results)      +0x08 sum (3 floats = a3 + a4, component-wise)      +0x14 collector S:
//   S+0x00 float 1.0 (set by 0x005C83A0)   S+0x04 vtable 0x005C8350   S+0x44 -> hit array (S+0x54)   S+0x48 -> end of the block   S+0x4C hit count   S+0x50 = a6
//   S+0x54 .. the end of the block (0x2000 bytes = 2048 dwords): the hit array.
// callThis(0x005C83A0, &S);  S+4 = 0x005C8350;  S+0x4C = 0;  S+0x44 = &S+0x54;  S+0x48 = block end;  S+0x50 = a6;   sum = a3 + a4 (float adds, stored as float)
// callThis(0x005C82D0, owner, &S, a3, &sum);                       // thunk to 0x005C8220: fills S+0x4C and the hit array
// for (i = 0; i != S+0x4C (re-read after every iteration); ++i)   // the loop starts only if the count is non-zero
//     acc |= (uint8_t)call455E00(ECX = a1, EDX = hit[i], stack: a3, a4, a6, a7, a5);   // custom convention: the hit node is passed in EDX, RET 0x14
// EAX at the RET: (S+0x4C as last read & 0xFFFFFF00) | acc -- `mov al,[acc]` leaves the upper 24 bits of the count in EAX.
// Verified in the function lab (tests/lab/ZTreeGroup_vf180.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf180(void* self, void* /*edx*/, void* a1, uint32_t /*a2*/, const void* a3, const void* a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    const uint32_t inner = rd<uint32_t>(self, 8);
    if (((rd<uint32_t>(rdp(self, 8), 0x3C) >> 10) & 1u) != 0) return inner & 0xFFFFFF00u;
    const uint32_t owner = h2::vcall<uint32_t>(self, 190);
    if (owner == 0) return 0;
    uint8_t frame[0x2068];                                         // the original's whole local block (hit array included): the callees write into it
    uint8_t* const sum = frame + 0x08;
    uint8_t* const S   = frame + 0x14;
    uint8_t acc = 0;
    h2::callThis<uint32_t>(0x005C83A0, S);
    wr<uint32_t>(S, 0x04, 0x005C8350u);
    wr<uint32_t>(S, 0x4C, 0);
    wr<uint32_t>(S, 0x44, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame + 0x68)));
    wr<uint32_t>(S, 0x48, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame + 0x2068)));
    wr<uint32_t>(S, 0x50, a6);
    wr<float>(sum, 0, rd<float>(a3, 0) + rd<float>(a4, 0));
    wr<float>(sum, 4, rd<float>(a3, 4) + rd<float>(a4, 4));
    wr<float>(sum, 8, rd<float>(a3, 8) + rd<float>(a4, 8));
    h2::callThis<uint32_t>(0x005C82D0, reinterpret_cast<void*>(static_cast<uintptr_t>(owner)), S, a3, sum);
    uint32_t count = rd<uint32_t>(S, 0x4C);
    if (count != 0) {
        typedef uint32_t(__fastcall * Fn455E00)(void* node, uint32_t hit, const void* p1, const void* p2, uint32_t p3, uint32_t p4, uint32_t p5);
        const Fn455E00 per = reinterpret_cast<Fn455E00>(h2::resolveCall(0x00455E00));
        uint32_t i = 0;
        do {
            const uint32_t hit = rd<uint32_t>(frame, 0x68 + i * 4);
            const uint32_t r = per(a1, hit, a3, a4, a6, a7, a5);
            acc = static_cast<uint8_t>(acc | static_cast<uint8_t>(r));
            count = rd<uint32_t>(S, 0x4C);
            ++i;
        } while (i != count);
    }
    return (count & 0xFFFFFF00u) | acc;
}

} // namespace h2::impl
