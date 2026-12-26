// ZLIST vtable slot 132 (also ZActionArbiter / ZConditionList) -- 0x00445360 -- append a record to the second list (this+0x1C) and store two 16-bit values in it.
//
//   uint32_t __thiscall ZLIST_vf132(ZLIST* this, uint32_t key, uint32_t lo, uint32_t hi);    // RET 12; EAX = (pointer returned by list->vf001(key)) - 4, all 32 bits
//
//   if (this->0x1C == 0) {                                        // lazily created container (same 0x1C-byte list class as this+0x18, built with arguments (2, 1))
//       mem = 0x004DFA10(0x1C);                                    // __cdecl allocator, the caller pops the argument
//       this->0x1C = mem ? 0x005ADE50(mem, 2, 1) : 0;              // __thiscall ctor, RET 8: args (2, 1); returns `this`
//   }
//   rec = this->0x1C->vf001(key);                                 // slot 1 (+0x04), RET 4: returns a pointer INTO the new element ([EAX] is the element + 4, see the original `sub eax,4`)
//   *(uint16_t*)(rec - 4 + 4) = (uint16_t)lo;  *(uint16_t*)(rec - 4 + 6) = (uint16_t)hi;       // `mov cx,[esp+0x1c]; mov dx,[esp+0x20]`: the LOW WORDS of the 2nd/3rd arguments
//   return rec - 4;                                                // `sub eax,4` is the last EAX write: the full register is returned (also when rec is an odd value)
//
// Both argument words are read before either store (cx, dx loaded first) and the two stores happen in the order +4, +6 of (rec-4).
// The original runs in an SEH frame (handler 0x0062CB1B frees `mem` if the constructor throws) that is not reproduced: if a callee throws, an outer handler runs instead and the raw allocation leaks.
// EAX: slot 1 of the container (0x005ADEC0 for the known class; every other vtable's slot 1 writes EAX on its paths too) returns a POINTER the original dereferences at once, so a leaky callee could not
// work in the game and no EAX preload is needed: plain vcall; ST0/EDX are not used.
// Assumptions the lab cannot check: the container's slot 1 pops exactly one argument; an allocation failure makes the original dereference a null container (crash; the lab drove that path only on
// the original, see the test header).
// Verified in the function lab (tests/lab/ZLIST_vf132.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIST_vf132(void* self, void* /*edx*/, uint32_t key, uint32_t lo, uint32_t hi) {
    if (rd<uint32_t>(self, 0x1C) == 0u) {
        void* const mem = h2::callCdecl<void*>(0x004DFA10, 0x1Cu);
        uint32_t made = 0u;
        if (mem != nullptr) made = h2::callThis<uint32_t>(0x005ADE50, mem, 2u, 1u);
        wr<uint32_t>(self, 0x1C, made);
    }
    void* const list = rdp(self, 0x1C);
    const uint32_t rec = h2::vcall<uint32_t>(list, 1, key);
    const uint16_t w0 = static_cast<uint16_t>(lo);
    const uint16_t w1 = static_cast<uint16_t>(hi);
    const uint32_t base = rec - 4u;
    wr<uint16_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(base)), 4, w0);
    wr<uint16_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(base)), 6, w1);
    return base;
}

} // namespace h2::impl
