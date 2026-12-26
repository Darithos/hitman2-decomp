// FUN_005b3120 -- 0x005B3120 -- constructor of the class with vtable 0x0065F328 (called from CConfigReader with `push 1 ; call`): clear the dword at +4, store the vtable, and run the
// initialiser 0x005B3340 when the flag byte argument is non-zero. Returns this.
//
//   void* __thiscall FUN_005b3120(void* this, uint32_t flag);     // RET 4; EAX = this (`mov eax,esi` before the ret: all of EAX)
//
//   this->[4] = 0 ;  this->[0] = 0x0065F328 ;                    // in this order (the flag byte is read first, `mov al,[esp+4] ; test al,al`: only the LOW BYTE of the argument counts)
//   if ((flag & 0xFF) != 0) 0x005B3340(this);                    // __thiscall, no stack argument (plain RET), ECX = this; its result is dead (EAX = this afterwards)
//   return this;
//
// Verified in the function lab (tests/lab/FUN_005b3120.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005b3120(void* self, void* /*edx*/, uint32_t flag) {
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint32_t>(self, 0, 0x0065F328u);
    if ((flag & 0xFFu) != 0u) h2::callThis<uint32_t>(0x005B3340, self);
    return self;
}

} // namespace h2::impl
