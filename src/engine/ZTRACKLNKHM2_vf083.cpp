// ZTRACKLNKHM2 vtable slot 83 -- 0x00509A90 -- (re)register the track-link's two configuration messages and apply the speed factor read from the scene configuration.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf083(ZTRACKLNKHM2* this);            // plain RET, no stack arguments; EAX = the result of 0x004846C0 (the last call)
//
// 0x00464770(this);                                           // __thiscall, no args, plain RET (358 bytes); result ignored
// v   = this.vf383();                                         // slot 0x5FC/4, no args
// a   = 0x00424330([0x006A8C64]->0x98, v);                    // GeomRefToPtr (__thiscall, 1 arg, RET 4)   -- g_pSysInterface (pointer, UNCHECKED) is re-read before EVERY use: 5 reads in all
// loc[1] = 0x00424310([0x006A8C64]->0x98, this);              // GeomPtrToRef, stored in the 12-byte local at +4
// H   = 0x00422270([0x006A8C64]->0x98);                       // GetSceneCom (`lea eax,[ecx+0x1C4B]`, plain RET): H = helper + 0x1C4B
// loc[0] = 0;  H.vf34(0x00684EB4 /*address of a global*/, &loc[0]);        // slot 0x88/4: (name, int* out)
// t = loc[0];  loc[2] = t;
// if (t != 0) {
//     vt = this->vtable;                                      // `mov ebp,[esi]`, read before the call below
//     r  = 0x004206E0([0x006A8C64]->0x98 /*ECX*/, 0x00688394, 0, 0x0068E0BC, 0xDF);          // RegisterZMsg, __thiscall, 4 stack args (RET 0x10), r = the FULL EAX (it is pushed whole)
//     vt[0x120/4 = 72](this, a, r, &loc[1]);                  // 3 stack args pushed as: &loc[1], r, a (RET 0xC)
// }
// G   = 0x00422260([0x006A8C64]->0x98);                       // GetGlobalCom (`mov eax,[0x006A8C84]`, plain RET, ECX unused)
// loc[0] = 0;  G.vf34(0x0068CA18 /*address of a global*/, &loc[0]);
// bits = (loc[0] == 1) ? 3.0f : (loc[0] == 2) ? 2.0f : (loc[0] == 3) ? 1.0f : 1.5f;       // dec / jz chain on the value the call stored
// return 0x004846C0(this, bits);                              // __thiscall, 1 stack arg, RET 4
//
// EAX AT THE RET: the result of 0x004846C0 on every path (all four exits are `call ; pop edi ; pop esi ; add esp,0xC ; ret`). 0x004846C0 loads EAX from its argument first thing (`mov eax,[esp+4]`), so
// the caller's EAX at the call (0 on the three matched paths, n-3 on the default) never reaches the result: a plain call is exact. Every other result is used as an argument or ignored.
// R2: the local array is 12 bytes like the original's `sub esp,0xC`; vf34 writes through &loc[0], vf72 reads through &loc[1]. The globals 0x006A8C64 (pointer, 5 reads) is the only one
// the function touches itself; the callee 0x00422260 reads 0x006A8C84 (mocked in the lab), the address-of values 0x00684EB4 / 0x00688394 / 0x0068E0BC / 0x0068CA18 are passed with h2::gaddr.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
typedef uint32_t(__thiscall* VF3)(void*, uint32_t, uint32_t, void*);
}

uint32_t __fastcall ZTRACKLNKHM2_vf083(void* self, void* /*edx*/) {
    uint32_t loc[3];
    h2::callThis<uint32_t>(0x00464770, self);
    const uint32_t v = h2::vcall<uint32_t>(self, 383);
    const uint32_t a = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), v);
    loc[1] = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    void* const scene = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98))));
    loc[0] = 0;
    h2::vcall<uint32_t>(scene, 34, h2::gaddr(0x00684EB4), &loc[0]);
    const uint32_t t = loc[0];
    loc[2] = t;
    if (t != 0u) {
        const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(self, 0)));
        const uint32_t r = h2::callThis<uint32_t>(0x004206E0, helper, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00688394))), 0u,
                                                    static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068E0BC))), 0xDFu);
        reinterpret_cast<VF3>(vt[72])(self, a, r, &loc[1]);
    }
    void* const com = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422260, h2::rdp(h2::gp(0x006A8C64), 0x98))));
    loc[0] = 0;
    h2::vcall<uint32_t>(com, 34, h2::gaddr(0x0068CA18), &loc[0]);
    const uint32_t n = loc[0];
    uint32_t bits;
    if (n == 1u) bits = 0x40400000u;
    else if (n == 2u) bits = 0x40000000u;
    else if (n == 3u) bits = 0x3F800000u;
    else bits = 0x3FC00000u;
    return h2::callThis<uint32_t>(0x004846C0, self, bits);
}

} // namespace h2::impl
