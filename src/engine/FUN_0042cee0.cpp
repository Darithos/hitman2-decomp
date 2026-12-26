// FUN_0042cee0 -- 0x0042CEE0 -- constructor of the class with vtable 0x0063F870 (callers ZBreath_ctor 0x0042D194, ZBloodSpray 0x0042DE84): run the base constructor 0x00455100 (ZSTDOBJ_ctor) with
// the three arguments, then set the vtable pointer. Returns this.
//
//   void* __thiscall FUN_0042cee0(void* this, uint32_t a0, uint32_t a1, uint32_t a2);   // RET 0xC; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00455100(this, a0, a1, a2);                     // __thiscall, three stack arguments pushed a2, a1, a0 (a0 = the first C argument), RET 0xC; its result is not used
//   this[0] = 0x0063F870;                             // AFTER the base constructor (it stores its own vtable first)
//   return this;
//
// The argument loads in the asm: eax = [esp+0xC] (a2), edx = [esp+4] (a0), then after `push esi` ecx = [esp+0xC] (a1); `push eax ; push ecx ; push edx`.
// Verified in the function lab (tests/lab/FUN_0042cee0.cpp): the callee is mocked and itself overwrites this[0], so the store order is checked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0042cee0(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x00455100, self, a0, a1, a2);
    h2::wr<uint32_t>(self, 0, 0x0063F870u);
    return self;
}

} // namespace h2::impl
