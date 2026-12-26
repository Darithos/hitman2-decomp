// FUN_005f1610 -- 0x005F1610 -- constructor of the class with vtable 0x00661C08: base constructor 0x005EC5A0 (with the argument), then set the vtable and clear the member at +0x63BD.
// Called by FUN_005f15b0 (0x005F15E9: `mov ecx,eax ; call 0x005F1610` after `push esi`, result not read there).
//
//   void* __thiscall FUN_005f1610(void* this, uint32_t a1);     // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005EC5A0(this, a1);            // __thiscall, RET 4, reads ECX; its result is not used (EAX is overwritten below)
//   [this] = 0x00661C08 ;  [this+0x63BD] = 0 ;  return this ;
// Verified in the function lab (tests/lab/FUN_005f1610.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f1610(void* self, void* /*edx*/, uint32_t a1) {
    h2::callThis<uint32_t>(0x005EC5A0, self, a1);
    h2::wr<uint32_t>(self, 0, 0x00661C08u);
    h2::wr<uint32_t>(self, 0x63BD, 0u);
    return self;
}

} // namespace h2::impl
