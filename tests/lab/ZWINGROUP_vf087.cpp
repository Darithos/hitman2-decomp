// Differential test: ZWINGROUP_vf087 (0x004B90B0) against the original code.
//  * the branch tests only the LOW WORD of a1 (CMP AX,0x8000): high words are random, and the low word is 0x8000, the neighbours 0x7FFF/0x8001/0x0000/0xFFFF, or random.
//  * message 0x8000: vtable slot 171 (RET 4, arg = a2) is a mock returning a full random EAX; only AL may be stored, as ONE byte at a2+0x10 (everything else in the block must stay).
//  * other messages: 0x0043E7D0 (__stdcall, RET 8, two stack args a1/a2 pushed as full dwords) is a direct-call mock; a2 is then an arbitrary value (not dereferenced).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINGROUP_vf087.cpp"

namespace {
uint32_t __fastcall MockZGeomVf087(void* s, void*, uint32_t a, uint32_t b) {      // __thiscall like the real ZGEOM_vf087: ECX = the caller's this, logged
    lab::rec(0x0043E7D0, s, a, b);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004B90B0, 49, ZWINGROUP_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004B90B0;
    lab::MockVT vt;
    vt.set(171, (void*)&lab::MockU32<171, void*>::fn);
    lab::CallMocks cm;
    cm.mock(0x0043E7D0, (void*)&MockZGeomVf087);
    cm.sites({0x004B90D7});                                                          // the `call 0x0043e7d0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], msg[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(msg, sizeof msg);
    static const uint32_t lows[] = {0x8000u, 0x7FFFu, 0x8001u, 0x0000u, 0xFFFFu, 0x0080u, 0x8100u, 0x4000u};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, msg, sizeof msg);
        lab::putp(self, 0, vt.slot);
        const uint32_t k = c.rng.below(8);
        uint32_t a1;
        if (k < 3)      a1 = (c.rng.u32() & 0xFFFF0000u) | 0x8000u;                  // the handled message, random high word
        else if (k < 6) a1 = (c.rng.u32() & 0xFFFF0000u) | lows[c.rng.below(8)];     // neighbours / other low words, random high word
        else if (k == 6) a1 = c.rng.u32();
        else            a1 = 0x00008000u;                                            // exactly 0x8000
        void* a2 = (a1 & 0xFFFFu) == 0x8000u ? (void*)msg : (c.rng.coin() ? (void*)msg : (void*)(uintptr_t)c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); },
                  [&] { return h2::impl::ZWINGROUP_vf087(self, nullptr, a1, a2); });
    }
}
