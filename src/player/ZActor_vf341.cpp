// ZActor vtable slot 341 -- 0x00469A10 -- ask the virtual slot 130 for a value, and if it is non-zero subtract the engine's field 0x40 from it.
//
//   uint32_t __thiscall ZActor_vf341(ZActor* this, uint32_t arg);     // RET 4; EAX = the result of the slot-130 call, or that minus [[0x006A8C64]+0x98]+0x40
//
// r = this->vf130(arg);                       // vtable +0x208, __thiscall, 1 stack arg (the callee pops it, RET 4); ECX = this
// if (r == 0) return r;                       // EAX = 0 from the TEST (the early RET 4)
// return r - [[0x006A8C64]->0x98]->0x40;      // g_pSysInterface (global POINTER) read AFTER the call
//
// Slot 130 of the receiver's class is 0x0047C630 (ZLNKOBJ_vf130) for ZActor and its only known subclass ZTRACKLNKHM2 (data/vtables_raw.json). That callee writes EAX
// on every path before anything else (`mov eax,[esi+0x5c]` at its entry), so a plain virtual call keeps the result and no EAX preload is needed.
// Globals read: 0x006A8C64 (pointer; the test gives it the engine fixture of tests/lab/sysif.h).
// Verified in the function lab (tests/lab/ZActor_vf341.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZActor_vf341(void* self, void* /*edx*/, uint32_t arg) {
    const uint32_t r = h2::vcall<uint32_t>(self, 130, arg);
    if (r == 0) return r;
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return r - h2::rd<uint32_t>(engine, 0x40);
}

} // namespace h2::impl
