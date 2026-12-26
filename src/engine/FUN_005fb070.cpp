// FUN_005fb070 -- 0x005FB070 -- slot 0 (0x006617DC) of the class with vtable 0x006617DC, called through a computed call from FUN_005ecd20 (0x005ECD8C: `mov ecx,[edi+0x8061] ; mov edx,[ecx] ; call [edx]`,
// no argument): reset the field at +0x28E, run 0x005FB100, then re-initialise the record table with FUN_005faec0.
//
//   uint32_t __thiscall FUN_005fb070(void* this);                    // plain RET, no stack argument; EAX = the result of FUN_005faec0
//
//   [this+0x28E] = 0 ;
//   0x005FB100(this) ;                   // __thiscall, no stack argument, plain RET (87 bytes: creates two events and a thread through the import table); its result is dead
//   return 0x005FAEC0(this) ;            // `mov ecx,esi ; pop esi ; jmp 0x005FAEC0`: a tail jump to a __thiscall that starts with `mov eax,[ecx+0x17D]`, so it writes ALL of EAX
//                                        // before any return and nothing the caller had in EAX survives (no preload needed)
//
// Verified in the function lab (tests/lab/FUN_005fb070.cpp: both callees mocked at their sites, the tail jump included). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fb070(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x28E, 0u);
    h2::callThis<uint32_t>(0x005FB100, self);
    return h2::callThis<uint32_t>(0x005FAEC0, self);
}

} // namespace h2::impl
