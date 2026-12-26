// ZConditionList::vf151 -- 0x0046BFD0 -- the dword of the element that follows the first one equal to `key` in the enumeration of the object at this->0x18 (vf19 / vf23); else vf12(0).
//
//   uint32_t __thiscall ZConditionList_vf151(ZConditionList* this, uint32_t key);                                   // RET 4
//
// l = this->0x18;  l.vf5();                                                                            // (the vtable of l is loaded before any null test, so l is never null here)
// l.vf19(&cookie);  found = false;
// for (e = l.vf23(&cookie); e; e = l.vf23(&cookie)) { if (found) return *(uint32_t*)e;  if (*(uint32_t*)e == key) found = true; }
// return l.vf12(0);
// (this->0x18 is re-read before every call; `cookie` is a 12-byte local of the original, only its address is passed.) Verified in the function lab
// (tests/lab/ZConditionList_vf151.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZConditionList_vf151(void* self, void* /*edx*/, uint32_t key) {
    void* l = rdp(self, 0x18);
    h2::vcall<void>(l, 5);
    bool found = false;
    l = rdp(self, 0x18);
    if (l != nullptr) {
        uint32_t cookie[3];
        h2::vcall<void>(l, 19, &cookie[0]);
        l = rdp(self, 0x18);
        void* e = h2::vcall<void*>(l, 23, &cookie[0]);
        while (e != nullptr) {
            if (found) return rd<uint32_t>(e, 0);
            if (rd<uint32_t>(e, 0) == key) found = true;
            l = rdp(self, 0x18);
            e = h2::vcall<void*>(l, 23, &cookie[0]);
        }
    }
    l = rdp(self, 0x18);
    return h2::vcall<uint32_t>(l, 12, 0u);
}

} // namespace h2::impl
