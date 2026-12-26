// FUN_0046f990 -- 0x0046F990 -- constructor-style initialiser of an embedded sub-object (callers pass ECX = owner+0x293 / similar): clear the dword at this+0x35, run the init body 0x0046F9B0 on this,
// return this. The stack argument (the owner pointer the callers push) is ignored; the callee pops it (RET 4).
//
//   void* __thiscall FUN_0046f990(void* this, void* /*owner*/);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   *(uint32_t*)(this + 0x35) = 0;                     // unaligned dword store, BEFORE the call
//   0x0046F9B0(this);                                  // __thiscall, no stack argument, plain RET; its result is dead
//   return this;
//
// Callers (4 direct sites: ZLNKWHANDS 0x004804A1 `push esi ; lea ecx,[esi+0x293] ; call`, ZIKLNKOBJ_ctor 0x0047004A / 0x00470056, ZIKHAND 0x0047FF6D): thiscall with one pushed argument; the result is used as `this`.
// Verified in the function lab (tests/lab/FUN_0046f990.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0046f990(void* self, void* /*edx*/, void* /*owner*/) {
    h2::wr<uint32_t>(self, 0x35, 0u);
    h2::callThis<uint32_t>(0x0046F9B0, self);
    return self;
}

} // namespace h2::impl
