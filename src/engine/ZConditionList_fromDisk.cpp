// ZConditionList_fromDisk -- 0x0046D5D0 -- zconditionlist.cpp: ZConditionList::fromDisk(SerialInfo_t& s). Reads the list back from a save stream:
//   s.slot29(0); s.slot23(&a); s.slot25(&b); s.slot23(&n)            // n = the number of corner-weight records (the original keeps n in its own argument slot)
//   empty the DynamicStack_t<SCornerWeights*> at [this+0x28] ({data, capacity, count}): pop every entry and operator delete it (0x004029D0, cdecl)
//   delete[] the data (0x004029D0), count = 0, capacity = n + 1, data = new[]((n + 1) * 4) (0x004DFA10, cdecl)
//   n times: w = operator new(0x98) (0x004DFA10) and zero its first 0x90 bytes (SCornerWeights ctor); 12 times: s.slot25(&w[k].weight), s.slot20(&name); when the name is
//   not empty, w[k].obj = 0x0046D800(sys->engine->[0xAD8]->slot144(name, 0)) (or 0 when the lookup gives 0), else 0; then s.slot20(&name) and w+0x90 = the same lookup
//   (without the empty-name test); push w onto the stack (grown to twice its capacity, entry by entry, when it is full).
//
//   uint32_t __thiscall ZConditionList_fromDisk(ZConditionList* this, SerialInfo_t* s);   // RET 4; EAX = n (the loop counter at the end; n when n == 0 too)
//
// Not reproduced (dead or self-faulting code of the original, see the coverage waiver of the test): the null-handler block of the pop loop (0x0046D632..0x0046D641,
// +0x62..+0x71: `mov eax,[0x006A8C88] ; ... call eax / int3`): the loop tests [stack+8] != 0 and, with no write in between, re-reads it and jumps to the handler only when
// it is 0, so the branch is never taken; and the `operator new` == 0 branch (0x0046D6D6..0x0046D6D9, +0x106..+0x109): with a null w the original writes through
// [0 + 4] / [0] in the very next loop (page-0 access), so that path cannot run.
// Globals: 0x006A8C64 (g_pSysInterface, pointer, re-read before each lookup); 0x006A8C88 only on the dead handler branch.
// Receiver classes: SerialInfo_t slots 29 / 23 / 25 / 20 (one argument each, from the pushes and the PS2 twin's calls: 0x78 / 0x60 / 0x68 / 0x60 there) and the engine
// table's slot 144 (two arguments): not resolved to a stored vtable from this code.
// Verified in the function lab (tests/lab/ZConditionList_fromDisk.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uint32_t ZConditionList_fromDisk_Lookup(uint32_t name) {
    void* table = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
    const uint32_t r = h2::vcall<uint32_t>(table, 144, name, 0u);
    return r ? h2::callThis<uint32_t>(0x0046D800, (void*)(uintptr_t)r) : 0u;
}
} // namespace

uint32_t __fastcall ZConditionList_fromDisk(void* self, void* /*edx*/, void* s) {
    uint32_t a = 0, b = 0, n = 0;
    h2::vcall<uint32_t>(s, 29, 0u);
    h2::vcall<uint32_t>(s, 23, (uint32_t)(uintptr_t)&a);
    h2::vcall<uint32_t>(s, 25, (uint32_t)(uintptr_t)&b);
    h2::vcall<uint32_t>(s, 23, (uint32_t)(uintptr_t)&n);

    // pop and delete every entry of the stack
    uint8_t* st = static_cast<uint8_t*>(h2::rdp(self, 0x28));
    while (h2::rd<uint32_t>(st, 8) != 0) {
        const uint32_t cnt = h2::rd<uint32_t>(st, 8) - 1;
        uint8_t* data = static_cast<uint8_t*>(h2::rdp(st, 0));
        h2::wr<uint32_t>(st, 8, cnt);
        h2::callCdecl<uint32_t>(0x004029D0, h2::rd<uint32_t>(data, cnt * 4));
        st = static_cast<uint8_t*>(h2::rdp(self, 0x28));
    }

    // fresh storage for n + 1 entries
    st = static_cast<uint8_t*>(h2::rdp(self, 0x28));
    const uint32_t oldData = h2::rd<uint32_t>(st, 0);
    const uint32_t n1 = n + 1;
    h2::callCdecl<uint32_t>(0x004029D0, oldData);
    h2::wr<uint32_t>(st, 8, 0);
    h2::wr<uint32_t>(st, 4, n1);
    h2::wr<uint32_t>(st, 0, h2::callCdecl<uint32_t>(0x004DFA10, n1 * 4));

    uint32_t i = 0;
    for (; i < n; ++i) {
        uint8_t* w = static_cast<uint8_t*>(h2::callCdecl<void*>(0x004DFA10, 0x98u));
        if (w)
            for (int k = 0; k < 12; ++k) {
                h2::wr<uint32_t>(w, 12 * k, 0);
                h2::wr<uint32_t>(w, 12 * k + 4, 0);
                h2::wr<uint32_t>(w, 12 * k + 8, 0);
            }
        uint8_t* e = w;
        for (int k = 0; k < 12; ++k, e += 12) {
            h2::vcall<uint32_t>(s, 25, (uint32_t)(uintptr_t)(e + 4));
            uint32_t name = 0;
            h2::vcall<uint32_t>(s, 20, (uint32_t)(uintptr_t)&name);
            uint32_t v = 0;
            if (h2::rd<uint8_t>((void*)(uintptr_t)name, 0) != 0) v = ZConditionList_fromDisk_Lookup(name);
            h2::wr<uint32_t>(e, 0, v);
        }
        uint32_t name2 = 0;
        h2::vcall<uint32_t>(s, 20, (uint32_t)(uintptr_t)&name2);
        h2::wr<uint32_t>(w, 0x90, ZConditionList_fromDisk_Lookup(name2));

        // push w (grow to twice the capacity when full)
        uint8_t* stk = static_cast<uint8_t*>(h2::rdp(self, 0x28));
        const uint32_t cap = h2::rd<uint32_t>(stk, 4);
        if (h2::rd<uint32_t>(stk, 8) >= cap) {
            uint8_t* old = static_cast<uint8_t*>(h2::rdp(stk, 0));
            const uint32_t ncap = cap * 2;
            const uint32_t fresh = h2::callCdecl<uint32_t>(0x004DFA10, ncap * 4);
            uint32_t lim = h2::rd<uint32_t>(stk, 4);
            h2::wr<uint32_t>(stk, 0, fresh);
            for (uint32_t j = 0; j < lim; ++j) {
                uint8_t* d = static_cast<uint8_t*>(h2::rdp(stk, 0));
                h2::wr<uint32_t>(d, j * 4, h2::rd<uint32_t>(old, j * 4));
                lim = h2::rd<uint32_t>(stk, 4);
            }
            h2::callCdecl<uint32_t>(0x004029D0, (uint32_t)(uintptr_t)old);
            h2::wr<uint32_t>(stk, 4, ncap);
        }
        const uint32_t cnt = h2::rd<uint32_t>(stk, 8);
        h2::wr<uint32_t>(h2::rdp(stk, 0), cnt * 4, (uint32_t)(uintptr_t)w);
        h2::wr<uint32_t>(stk, 8, h2::rd<uint32_t>(stk, 8) + 1);
    }
    return i;   // == n
}

} // namespace h2::impl
