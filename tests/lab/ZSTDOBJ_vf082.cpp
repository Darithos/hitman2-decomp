// Differential test: ZSTDOBJ_vf082 (0x00455290) against the original code. The only call (0x005BBFA0, __thiscall on the this+8 object, RET 8 = two stack args) is mocked: both
// sides log its `this` (the inner object) and both arguments, and its scripted EAX is returned unchanged. When bit 30 of inner+0x3C is clear the original never writes EAX:
// it returns the CALLER's EAX, supplied through lab::EaxThunk (random K per case) and passed to ours as `entryEax`; all 32 bits are compared on both paths.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZSTDOBJ_vf082.cpp"

LAB_TEST(0x00455290, 25, ZSTDOBJ_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);                        // plain RET
    lab::EaxThunk th(0x00455290);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x004552A3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t inner[2][0x80];                              // two different inner objects: the call's `this` must follow the this+8 pointer
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(inner[0], sizeof inner[0]);
    sc.add(inner[1], sizeof inner[1]);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, inner[0], sizeof inner[0]);
        lab::fill(c.rng, inner[1], sizeof inner[1]);
        uint8_t* const in = inner[c.rng.u32() & 1];
        lab::putp(self, 8, in);
        switch (i & 7) {                                             // the tested bit is bit 30 of the dword at +0x3C: vary the neighbours explicitly
            case 0: lab::put32(in, 0x3C, 0x40000000u); break;
            case 1: lab::put32(in, 0x3C, 0xBFFFFFFFu); break;        // everything but bit 30
            case 2: lab::put32(in, 0x3C, 0x20000000u); break;
            case 3: lab::put32(in, 0x3C, 0x80000000u); break;
            case 4: lab::put32(in, 0x3C, 0xFFFFFFFFu); break;
            case 5: lab::put32(in, 0x3C, 0x00000040u); break;        // bit 6 only: a byte test of the wrong byte must not see bit 30
            case 6: lab::put32(in, 0x3C, 0u); break;
            default: break;
        }
        const uint32_t k = c.rng.u32();                              // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSTDOBJ_vf082(self, k); });
    }
}
