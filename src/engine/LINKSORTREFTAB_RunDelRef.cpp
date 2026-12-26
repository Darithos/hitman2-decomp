// LINKSORTREFTAB::RunDelRef -- 0x005AF6D0 -- (data ref 0x0065F0DC: slot 17 of the vtable at 0x0065F098; direct caller 0x005F1041: `push edx ; lea ecx,[esp+0x20] ; call`) delete the element the
// iterator `pRun` currently stands on: forget it as the last-added element if it is that one, then delete it in the base class.
//
//   uint32_t __thiscall LINKSORTREFTAB_RunDelRef(void* this, void* pRun);       // RET 4; EAX = the result of 0x005AF460 (see below)
//
//   cur = this->vf24(pRun);                            // call [vt+0x60], one stack argument (the slot target 0x005AF530 ends in RET 4); ECX = this
//   if ([this+0x28] == cur) [this+0x28] = 0;           // the field is RE-READ after the call (the callee may change it)
//   return 0x005AF460(this, pRun);                     // __thiscall, one stack argument (RET 4, reads ECX first): LINKREFTAB::RunDelRef; the last call, its EAX is ours
//
// Callee-EAX rule: 0x005AF460 has two RETs (0x005AF516 / 0x005AF527), both reached after `mov eax,[esi+4]` (0x005AF502): it writes the whole of EAX on every path (checked in the asm), so a
// plain call returns the right EAX. The vf24 result is used only in the comparison (`cmp [esi+0x28],eax`).
// Verified in the function lab (tests/lab/LINKSORTREFTAB_RunDelRef.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall LINKSORTREFTAB_RunDelRef(void* self, void* /*edx*/, void* pRun) {
    const uint32_t cur = h2::vcall<uint32_t>(self, 24, pRun);
    if (h2::rd<uint32_t>(self, 0x28) == cur) h2::wr<uint32_t>(self, 0x28, 0u);
    return h2::callThis<uint32_t>(0x005AF460, self, pRun);
}

} // namespace h2::impl
