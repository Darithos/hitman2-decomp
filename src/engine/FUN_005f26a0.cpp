// FUN_005f26a0 -- 0x005F26A0 -- constructor of the class with vtable 0x00661DA8: base constructor 0x005EC5A0(a1), clear three fields, set the vtable; returns this.
//
//   void* __thiscall FUN_005f26a0(void* this, uint32_t a1);      // RET 4 (caller 0x005F2459: `push esi ; mov ecx,eax ; call`, result used)
//
//   0x005EC5A0(this, a1);                // __thiscall, RET 4 (read from its asm), result not used (EAX is overwritten below)
//   [this+0x63C1] = 0 ; [this+0x63C5] = 0 ; [this+0x63BD] = 0 ; [this] = 0x00661DA8 ; return this ;     // `mov eax,esi`: all of EAX = this
// Verified in the function lab (tests/lab/FUN_005f26a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f26a0(void* self, void* /*edx*/, uint32_t a1) {
    h2::callThis<uint32_t>(0x005EC5A0, self, a1);
    h2::wr<uint32_t>(self, 0x63C1, 0u);
    h2::wr<uint32_t>(self, 0x63C5, 0u);
    h2::wr<uint32_t>(self, 0x63BD, 0u);
    h2::wr<uint32_t>(self, 0, 0x00661DA8u);
    return self;
}

} // namespace h2::impl
