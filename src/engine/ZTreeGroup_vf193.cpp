// ZTreeGroup vtable slot 193 -- 0x00456CD0 -- a virtual call, then a tail call with a different `this`.
//
//   uint32_t __thiscall ZTreeGroup_vf193(ZTreeGroup* this, void* a1);        // RET 4
//
//   if (a1->0x64 == 0) return 0;                                    // EAX = the loaded 0 (`mov eax,[esi+0x64]; test eax,eax; jz ... ret 4`)
//   ecx = this->vf190();                                            // call [vtable+0x2F8]; its result becomes the new ECX
//   return callThis(0x005C7FB0, ecx, a1->0x64);                     // `mov ecx,[esi+0x64]` is RE-READ after the call (memory could have changed);
//                                                                   // it overwrites the stack argument slot, then `jmp 0x005C7FB0` (callee RET 4)
//
// EAX: 0 on the early path, else the tail callee's EAX. Callee-EAX: slot 190 of ZTreeGroup/ZROOM is 0x00456500 (`mov eax,[ecx+0x71]; ret`), it writes all of EAX; and
// 0x005C7FB0 writes EAX at its second instruction (`mov eax,[edx+4]`) before any read, so its result does not depend on the entry EAX (no entryEax needed).
// Verified in the function lab (tests/lab/ZTreeGroup_vf193.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf193(void* self, void* /*edx*/, void* a1) {
    if (rd<uint32_t>(a1, 0x64) == 0u) return 0u;
    const uint32_t newThis = h2::vcall<uint32_t>(self, 190);
    return h2::callThis<uint32_t>(0x005C7FB0, reinterpret_cast<const void*>(static_cast<uintptr_t>(newThis)), rd<uint32_t>(a1, 0x64));
}

} // namespace h2::impl
