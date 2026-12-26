// ZAllocMany vtable slot 186 -- 0x00422730 -- if this is non-null, call 0x00422880 (DeleteEvent) on the engine object kept at g_pSysInterface+0x98.
//
//   uint32_t __thiscall ZAllocMany_vf186(ZAllocMany* this, uint32_t arg);     // RET 4; EAX = the result of 0x00422880, or the caller's EAX when this == 0
//
// if (this == 0) return <entry EAX>;                                          // the JZ path never writes EAX
// engine = [0x006A8C64]->0x98;                                                // g_pSysInterface (global POINTER, used unchecked)
// return 0x00422880(engine /*ECX*/, arg, this);                               // __thiscall, 2 stack args (RET 8): the first pushed is `this`, so arg is the first C argument
//
// Callee-EAX: 0x00422880 (DeleteEvent) writes EAX before every exit (`mov eax,[esi+0x28]` / `mov eax,[esi]` / `mov eax,[esi+0x6a]`), and what it leaves
// comes from memory or from the virtual callees it makes, never from the entry EAX, so the plain call keeps the callee's full EAX (no preload).
// Globals read: 0x006A8C64 (pointer; the test gives it the lab::SysIf fixture).
// Verified in the function lab (tests/lab/ZAllocMany_vf186.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAllocMany_vf186(void* self, uint32_t entryEax, uint32_t arg) {
    if (self == nullptr) return entryEax;
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00422880, engine, arg, self);
}

} // namespace h2::impl
