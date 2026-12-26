// FUN_005cd050 -- 0x005CD050 -- (data ref 0x0065F728: slot 13 of the vtable at 0x0065F6F4) look an element up through slot 2 of this's own vtable and return a dword of it.
//
//   uint32_t __thiscall FUN_005cd050(void* this, uint32_t key);       // RET 4; EAX = [r+0x11] (an UNALIGNED dword) or 0 (`xor eax,eax`), all of EAX on both paths
//
//   r = this->vf2(key, 0);                             // call [vt+8]; ECX is still `this`; two stack arguments (the slot target 0x005CC7B0 ends in RET 8 and reads [esp+4], [esp+8])
//   return r ? *(uint32_t*)(r + 0x11) : 0;
//
// The slot-2 result is tested in full (`test eax,eax`) and is a node pointer (0x005CC7B0 returns `eax & mask`, 0 or a pointer: it writes the whole of EAX), so a plain vcall is exact here.
// Slot read from the vtable data of the class holding this function (0x0065F6F4: [0]=0x005CCA50, [1]=0x005CCFC0, [2]=0x005CC7B0): vtables_raw.json does not list the class.
// Verified in the function lab (tests/lab/FUN_005cd050.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005cd050(void* self, void* /*edx*/, uint32_t key) {
    void* const r = h2::vcall<void*>(self, 2, key, 0u);
    if (r) return h2::rd<uint32_t>(r, 0x11);
    return 0u;
}

} // namespace h2::impl
