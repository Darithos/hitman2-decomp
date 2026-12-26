// ZHITMAN2_DualWeaponsUnEquipFast -- 0x00519580 -- zhitman2.cpp (ZHITMAN2::DualWeaponsUnEquipFast): when Hitman holds a dual-weapon object (this+0x11C3) and this->vf239(-1) is false, and both
// hands hold a weapon (w1 = this->vf309(), w2 = this->vf308()): the dual object gets the mean of the two weapons' vf206 values (vf207) and w1->vf204() (vf205), this+0x11C3 is cleared,
// this->vf325(0, 1) / this->vf324(0, 1), both weapons get vf179(0, [[g_pSysInterface]+0x98]+0xAD8, 1) and vf127(1); then the engine's object 0x00422270(engine) is asked (vf34) for the id of
// the name at 0x00686370 into a local (cleared first), 0x00424330(engine, id) turns it into an object o; when o and o->vf58(0x00684994) = q are non-null, q->vf52(w1).
//
//   void* __thiscall ZHITMAN2_DualWeaponsUnEquipFast(void* this);   // plain RET, no stack arguments; ECX = this (read before written)
//   EAX = the old this+0x11C3 (the dual object, `mov eax,ebp`), or 0 (`xor eax,eax`) on the early exits -- all of EAX written on every path.
//
// Slots (byte offset / 4): 0x3BC = 239 (1 arg), 0x4D4 = 309, 0x4D0 = 308, 0x338 = 206, 0x33C = 207 (1 arg), 0x330 = 204, 0x334 = 205 (1 arg), 0x514 = 325 (2 args), 0x510 = 324 (2 args),
// 0x2CC = 179 (3 args), 0x1FC = 127 (1 arg), 0x88 = 34 (2 args), 0xE8 = 58 (1 arg), 0xD0 = 52 (1 arg). Pop counts = the pushes right before each call: the original balances its stack with its
// own pops at the end, every push before a virtual call is consumed by that call (the `push ebx` at 0x005195D4 is the save of EBX, popped at 0x005196FF, not an argument: that is the
// prep's SPLIT-FAR reading). The dual object's vtable is read BEFORE w1->vf204() (`mov ebx,[eax]` at 0x00519605) and the slot 205 call goes through that saved vtable; this+0x11C3 is re-read
// for its ECX. g_pSysInterface is read anew at each use (as the original does). Verified in the function lab (tests/lab/ZHITMAN2_DualWeaponsUnEquipFast.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZHITMAN2_DualWeaponsUnEquipFast(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 0x11C3) == 0) return 0;
    if ((h2::vcall<uint32_t>(self, 239, 0xFFFFFFFFu) & 0xFFu) != 0) return 0;
    void* w1 = h2::vcall<void*>(self, 309);
    void* w2 = h2::vcall<void*>(self, 308);
    if (w1 == nullptr || w2 == nullptr) return 0;

    const uint32_t a = h2::vcall<uint32_t>(w1, 206);
    const uint32_t b = h2::vcall<uint32_t>(w2, 206);
    h2::vcall<uint32_t>(h2::rdp(self, 0x11C3), 207, (a + b) >> 1);
    void* dualVt = h2::rdp(h2::rdp(self, 0x11C3), 0);                      // read before the next call
    const uint32_t r = h2::vcall<uint32_t>(w1, 204);
    typedef uint32_t(__thiscall * Slot205)(void*, uint32_t);
    reinterpret_cast<Slot205>(h2::rd<uint32_t>(dualVt, 0x334))(h2::rdp(self, 0x11C3), r);

    void* const old = h2::rdp(self, 0x11C3);
    h2::wr<uint32_t>(self, 0x11C3, 0);
    h2::vcall<uint32_t>(self, 325, 0u, 1u);
    h2::vcall<uint32_t>(self, 324, 0u, 1u);
    const uint32_t v1 = h2::rd<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
    h2::vcall<uint32_t>(w1, 179, 0u, v1, 1u);
    const uint32_t v2 = h2::rd<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
    h2::vcall<uint32_t>(w2, 179, 0u, v2, 1u);
    h2::vcall<uint32_t>(w1, 127, 1u);
    h2::vcall<uint32_t>(w2, 127, 1u);

    void* names = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    uint32_t id = 0;
    h2::vcall<uint32_t>(names, 34, 0x00686370u, &id);
    void* o = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), id);
    if (o != nullptr) {
        void* q = h2::vcall<void*>(o, 58, 0x00684994u);
        if (q != nullptr) h2::vcall<uint32_t>(q, 52, w1);
    }
    return (uint32_t)(uintptr_t)old;
}

} // namespace h2::impl
