// ZParticleController vtable slot 6 -- 0x00446A00 -- load the controller from the stream `s`: base class part, a 0x28000-byte block at this+0x18, a dword, a count and `count` pairs of dwords,
// then a 0x1C604-byte block into the buffer whose pointer is stored at this+0x2841C; finally register this in the helper object (GeomPtrToRef) and keep the reference at helper+0x14.
//
//   uint32_t __thiscall ZParticleController_vf006(ZParticleController* this, void* s);            // RET 4; EAX = (0x00424310 result & 0xFFFFFF00) | 1 (`mov al,1`)
//
// 0x0043BC30(this, s);                                           // __thiscall, 1 stack arg, RET 4, result unused (AL = 1)
// s.vf6(this + 0x18, 0x28000);                                   // vtable +0x18 (s->0 read here), 2 stack args: (buffer, size), result unused
// 0x0042BDE0(s, this + 0x28018);                                 // `operator>>(int*)`: __thiscall, 1 stack arg, RET 4 (reads 4 bytes through s.vf6)
// 0x0042BDE0(s, &count);                                         // the original passes the address of its OWN ARGUMENT SLOT (lea eax,[esp+0x10]) as the destination: a local here
// for (i = 0; count != 0 && i < count; ...) {                    // do { } while (++i < count) (unsigned), `count` is RE-READ from memory after every iteration; skipped when it is 0
//     0x0042BDE0(s, this + 0x2801C + 8*i);  0x0042BDE0(s, this + 0x28020 + 8*i);
// }
// s.vf6(this->0x2841C, 0x1C604);                                 // vtable +0x18 (s->0 RE-READ), the buffer pointer is a value read from this+0x2841C
// h = [0x006A8C64]->0x98;  e = 0x00424310(h, this);              // GeomPtrToRef, __thiscall, 1 stack arg; g_pSysInterface (global POINTER, used unchecked)
// h = [0x006A8C64]->0x98;  h->0x14 = e;                          // g_pSysInterface re-read
// return (e & 0xFFFFFF00) | 1;                                   // `mov al,1` after the store: the upper 24 bits are 0x00424310's result (full EAX, audit: not leaky)
// Callee-EAX: no callee result is returned except through 0x00424310 (non-leaky); 0x0043BC30 (AL = 1), 0x0042BDE0 (EAX = s) and slot 6 results are overwritten / unused.
// Global read: 0x006A8C64 (pointer, twice). Verified in the function lab (tests/lab/ZParticleController_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZParticleController_vf006(void* self, void* /*edx*/, void* s) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    uint32_t count = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s));        // the original's argument slot (overwritten through the pointer below)
    h2::callThis<uint32_t>(0x0043BC30, self, s);
    h2::vcall<uint32_t>(s, 6, static_cast<void*>(t + 0x18), 0x28000u);
    h2::callThis<uint32_t>(0x0042BDE0, s, static_cast<void*>(t + 0x28018));
    h2::callThis<uint32_t>(0x0042BDE0, s, static_cast<void*>(&count));
    volatile const uint32_t& cnt = count;                          // re-read after every call
    if (cnt != 0u) {
        uint32_t i = 0;
        uint8_t* p = t + 0x28020;
        do {
            h2::callThis<uint32_t>(0x0042BDE0, s, static_cast<void*>(p - 4));
            h2::callThis<uint32_t>(0x0042BDE0, s, static_cast<void*>(p));
            ++i;
            p += 8;
        } while (i < cnt);
    }
    const uint32_t buf = h2::rd<uint32_t>(self, 0x2841C);
    h2::vcall<uint32_t>(s, 6, buf, 0x1C604u);
    const void* helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t e = h2::callThis<uint32_t>(0x00424310, helper, self);
    helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    h2::wr<uint32_t>(const_cast<void*>(helper), 0x14, e);
    return (e & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
