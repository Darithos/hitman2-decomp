// FUN_00472250 -- 0x00472250 -- constructor-like initialiser of a two-field record: this->f0 = 0 ; this->f4 = a1 ; returns this.
//
//   void* __thiscall FUN_00472250(void* this, uint32_t a1);     // RET 4; EAX = this (`mov eax,ecx`, all of EAX)
//
//   [this+0] = 0 ;  [this+4] = a1 ;  return this ;
//
// Direct callers (FUN_0042C120, ZIKLNKOBJ_ctor, AddEventToTypeLists): `push esi ; mov ecx,eax ; call 0x00472250` = __thiscall with one stack argument; the result is used as this.
// Verified in the function lab (tests/lab/FUN_00472250.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_00472250(void* self, void* /*edx*/, uint32_t a1) {
    h2::wr<uint32_t>(self, 0, 0u);
    h2::wr<uint32_t>(self, 4, a1);
    return self;
}

} // namespace h2::impl
