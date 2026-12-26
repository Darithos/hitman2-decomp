// ZLoadGame::operator>>(char**) -- 0x0042BFA0 -- read a length-prefixed block from the load stream into a freshly allocated buffer; return the object.
//
//   ZLoadGame* __thiscall ZLoadGame_op5(ZLoadGame* this, char** dst);   // RET 4, EAX = this (ESI) on both paths
//
// len = <local>;  this->vf6(&len, 4);                       (virtual slot 6 = +0x18; the stream read: pointer, byte count)
// n = len;
// if (n == 0) { *dst = 0; return this; }
// p = 0x004DFA10(n);                                        (__cdecl, one stack arg: the allocator; the caller pops it)
// *dst = p;                                                 (stored BEFORE the vtable of `this` is loaded, so `dst` aliasing this+0 matters)
// this->vf6(p, len);                                        (len is RE-READ from the local after the allocator returned)
// return this;
// Verified in the function lab (tests/lab/ZLoadGame_op5.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZLoadGame_op5(void* self, void* /*edx*/, void* dst) {
    uint32_t len;                              // the original's 4-byte local at S-4 (PUSH ECX); only its address is passed
    h2::vcall<uint32_t>(self, 6, &len, 4u);
    const uint32_t n = len;
    if (n == 0) {
        wr<uint32_t>(dst, 0, 0u);
        return self;
    }
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, n);
    const uint32_t len2 = len;                 // re-read after the allocator call
    wr<uint32_t>(dst, 0, p);
    h2::vcall<uint32_t>(self, 6, p, len2);
    return self;
}

} // namespace h2::impl
