// Differential test: ZGEOM_ctor (0x0043BAF0) against the original code. Lab v2: the call 0x0043BC90 (__thiscall, RET 4 = one stack dword) is mocked; it logs `this` and its
// argument, logs the fields the constructor touches (this+0..0x14 and owner+0x54) as they are AT the call, and then scribbles over them, so the log shows which
// stores come before the call (and in which order) and the post-state shows which come after. Some cases put the owner so close to `this` that owner+0x54 lands on this+0 / +4 / +8: the order of the first four stores is then visible too.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_ctor.cpp"

namespace {
uint8_t* g_owner = nullptr;
uint32_t __fastcall ZGEOM_ctor_Mock(void* self, void*, uint32_t a) {
    lab::rec(0x0043BC90, self, a);
    for (uint32_t off = 0; off <= 0x14; off += 4) lab::g_env.log.push_back(lab::get32(self, off));   // the fields as they are AT the call (stores before it)
    lab::g_env.log.push_back(lab::get32(g_owner, 0x54));
    for (uint32_t off = 0; off <= 0x18; off += 4) lab::put32(self, off, lab::ret32());
    lab::put32(g_owner, 0x54, lab::ret32());
    return lab::ret32();                                                      // ignored by the original (it returns `this`)
}
}

LAB_TEST(0x0043BAF0, 63, ZGEOM_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, void*);      // RET 12; EAX = this
    const Fn original = (Fn)0x0043BAF0;
    lab::CallMocks cm;
    cm.mock(0x0043BC90, (void*)&ZGEOM_ctor_Mock);
    cm.sites({0x0043BB0F});                                                   // the `call 0x0043bc90` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[0x200];                                           // `this` lives at blk+0x100 (so an owner can sit just below it)
    alignas(16) uint8_t own[0x100];                                           // a separate owner object
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    sc.add(own, sizeof own);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, own, sizeof own);
        uint8_t* const self = blk + 0x100;
        uint8_t* owner = own;
        switch (i % 8) {
            case 1: owner = self - 0x54; break;                               // owner+0x54 == this+0x00
            case 2: owner = self - 0x50; break;                               // owner+0x54 == this+0x04
            case 3: owner = self - 0x4C; break;                               // owner+0x54 == this+0x08
            case 4: owner = self - 0x48; break;                               // owner+0x54 == this+0x0C
            case 5: owner = self; break;                                      // owner == this
            default: break;
        }
        g_owner = owner;
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, owner); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZGEOM_ctor(self, nullptr, a1, a2, owner); });
    }
}
