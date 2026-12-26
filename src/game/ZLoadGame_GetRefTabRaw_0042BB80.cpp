// ZLoadGame::GetRefTabRaw(<stream-like ref-tab>*) -- 0x0042BB80 -- read a counted list of dwords from the load stream and hand each one to the object's slot 1.
//
//   uint32_t __thiscall ZLoadGame_GetRefTabRaw_0042BB80(ZLoadGame* this, void* tab);     // RET 4; EAX = the count (the last value of the count slot, 0 on the empty path)
//
// 1. tab->vf3()                               (slot 3 = +0x0C, no stack args; result ignored)
// 2. this->vf5(&count)                        (slot 5 = +0x14, ONE stack argument; the original passes the address of its own ARGUMENT SLOT ([esp+0x14]) as the "count" output)
// 3. for (i = 0; i != count; ) {              (count is re-read from memory after each iteration; the loop is skipped when count == 0)
//        this->vf5(&v);                       (v = the local saved-ECX slot [esp+0xC] of the original)
//        tab->vf1(v);                         (slot 1 = +0x04, ONE stack argument; the vtable pointer of tab is read for each call)
//        ++i; }
// return count;
//
// Why this is a 'computed' function: it only has virtual calls whose receivers are loaded from objects (tab) or `this`; nothing needs a thunk. The jump-table / tail-jump blockers do not occur.
// EAX AT THE RET: `mov eax,[esp+0x14]` right before the `cmp ebx,eax; jnz` (loop path, EAX == count when the loop ends) or EAX == count == 0 (`test eax,eax; jz`): always the
// full count value. The results of the virtual calls are not used (all overwritten by the following mov eax), so no callee-EAX concern.
// Frame of the original (T = entry ESP = the return address): v = T-4 (the pushed ECX slot), count = T+4 (the caller's argument slot, which the original uses as a variable). A callee that
// writes through &v has 4 bytes of room (the next dword is the return address), through &count 4 bytes (then the caller's frame): the local array reproduces that layout
// (loc[0] = v, loc[1] = placeholder for the return address, loc[2] = count). The original destroys its caller's argument slot, a dead slot after the call; the reimplementation keeps
// count in a local instead (NOT observable by a caller that follows the calling convention).
// Verified in the function lab (tests/lab/ZLoadGame_GetRefTabRaw_0042BB80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLoadGame_GetRefTabRaw_0042BB80(void* self, void* /*edx*/, void* tab) {
    uint32_t loc[3];                           // [0] = v (T-4), [1] = placeholder for the return address (T), [2] = count (T+4)
    loc[1] = 0;
    h2::vcall<uint32_t>(tab, 3);
    h2::vcall<uint32_t>(self, 5, &loc[2]);
    uint32_t eax = loc[2];
    uint32_t i = 0;
    if (eax != 0) {
        do {
            h2::vcall<uint32_t>(self, 5, &loc[0]);
            h2::vcall<uint32_t>(tab, 1, loc[0]);
            eax = loc[2];
            ++i;
        } while (i != eax);
    }
    return eax;
}

} // namespace h2::impl
