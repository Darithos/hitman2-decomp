// CCheckVisible_OnSeerObjectAdd -- 0x0048DF90 -- "a (seer, object) pair was added" notification of CCheckVisible (referenced only from the vtable slot at 0x0064BCCC): register the seer
// id and the object id of the pair record and link them.
//
//   uint32_t __thiscall CCheckVisible_OnSeerObjectAdd(void* this, const uint32_t* pair);   // RET 4; EAX = 0 (`xor eax,eax`, all of EAX)
//
//   seerId = pair[0];  objId = pair[1];                  // both read before the first call (`mov edi,[eax+4] ; mov eax,[eax]`)
//   s = 0x0048E600(this, seerId);                        // AddSeer:   __thiscall, one stack argument, RET 4, returns the slot index (all of EAX on every path)
//   o = 0x0048E7E0(this, objId);                         // AddObject: __thiscall, one stack argument, RET 4, returns the slot index (all of EAX on every path)
//   0x0048E9A0(this, s, o);                              // AddSeerObject: __thiscall, two stack arguments (s first, o second: `push o ; push s`), RET 8; result dead
//   return 0;
//
// Callee-EAX: 0x0048E600 and 0x0048E7E0 write EAX in full on every normal path (`mov eax,[esp+0xc]` / `xor eax,eax`); their results are only used as arguments. The result of
// 0x0048E9A0 is dead. Verified in the function lab (tests/lab/CCheckVisible_OnSeerObjectAdd.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCheckVisible_OnSeerObjectAdd(void* self, void* /*edx*/, const void* pair) {
    const uint32_t objId = h2::rd<uint32_t>(pair, 4);
    const uint32_t seerId = h2::rd<uint32_t>(pair, 0);
    const uint32_t s = h2::callThis<uint32_t>(0x0048E600, self, seerId);
    const uint32_t o = h2::callThis<uint32_t>(0x0048E7E0, self, objId);
    h2::callThis<uint32_t>(0x0048E9A0, self, s, o);
    return 0u;
}

} // namespace h2::impl
