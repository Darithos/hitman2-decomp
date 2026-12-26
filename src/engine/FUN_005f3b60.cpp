// FUN_005f3b60 -- 0x005F3B60 -- sound.cpp: create a sound buffer with a fixed 0x30-byte format descriptor: ask this.vf15 for the buffer object, let it initialise itself from the descriptor
// (buffer.vf2(&desc, 1)); return the buffer on success, otherwise destroy it (buffer.vf1(1)) and return 0.
//
//   uint32_t __thiscall FUN_005f3b60(void* this);            // plain RET, no stack argument (ECX = this is read first: `mov eax,[ecx]`)
//
//   desc[12 dwords] (a 0x30-byte frame local): [0]=6 [1]=0 [2]=1 [3]=0x5622 [4]=0x10 [5]=0x20 [6]=UNINITIALISED [7]=1 [8]=0 [9]=0x10 [10]=2 [11]=1
//   buf = this.vf15();                                       // call [vt+0x3C], no stack argument; the result is only used as a pointer (and returned as ESI)
//   if ((uint8_t)buf.vf2(&desc, 1)) return buf;              // call [vt+0x08], two stack arguments (the descriptor address, 1); only AL is tested
//   buf.vf1(1);                                              // call [vt+0x04], one stack argument (1): the scalar deleting destructor of the buffer
//   return 0;
//
// Slots: 0x3C/4 = 15 (this), 8/4 = 2, 4/4 = 1 (the buffer's vtable): receiver unknown slot 15 / 2 / 1 (the sound classes' vtables are not in data/vtables_raw.json; the prep lists this function
// as SPLIT-FAR for the generic-root disagreement, judged not real: the arguments pushed before each call are all popped by that call here). R2: the descriptor array has the original's 0x30 bytes
// (the callee may write all of it); desc[6] (offset 0x18) is never written by the original. EAX is fully written on every path (the buffer pointer or 0). No globals.
// Verified in the function lab (tests/lab/FUN_005f3b60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f3b60(void* self, void* /*edx*/) {
    uint32_t desc[12];
    desc[4] = 0x10u;
    desc[10] = 2u;
    desc[5] = 0x20u;
    desc[2] = 1u;
    desc[7] = 1u;
    desc[9] = 0x10u;
    desc[3] = 0x5622u;
    desc[11] = 1u;
    desc[1] = 0u;
    desc[8] = 0u;
    desc[0] = 6u;
    const uint32_t buf = h2::vcall<uint32_t>(self, 15);
    const uint8_t ok = static_cast<uint8_t>(h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(buf)), 2, reinterpret_cast<uint32_t>(&desc[0]), 1u));
    if (ok != 0) return buf;
    h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(buf)), 1, 1u);
    return 0u;
}

} // namespace h2::impl
