// Differential test: ZFRAME_vf148 (0x004C16C0) against the original code. Lab v2: the only call, 0x004C1120 (__thiscall, no stack arguments, plain RET), is mocked and returns a
// random full EAX. Three paths: both fields equal the arguments (no call, EAX = argument a), first field differs, first field equal but second differs. The post-state shows
// the two stores; the call log shows whether (and with which `this`) the rebuild ran.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZFRAME_vf148.cpp"

LAB_TEST(0x004C16C0, 46, ZFRAME_vf148) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);                    // RET 8
    const Fn original = (Fn)0x004C16C0;
    lab::CallMocks cm;
    cm.mock(0x004C1120, (void*)&lab::MockU32<0x004C1120>::fn);
    cm.sites({0x004C16E6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x100];                                                // two different `this` objects: the accesses must follow the pointer
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        uint8_t* const me = self[c.rng.u32() & 1];
        uint32_t a = c.rng.u32(), b = c.rng.u32();
        if ((i & 7) == 0) { a = 0; b = 0; }                                            // boundary values
        if ((i & 7) == 1) { a = 0xFFFFFFFFu; b = 0x80000000u; }
        switch (c.rng.u32() & 3) {                                                     // which fields already hold the arguments
        case 0: break;                                                                 // random: both usually differ
        case 1: lab::put32(me, 0xC0, a); break;                                        // only the first matches -> compare of the second decides (usually differs)
        case 2: lab::put32(me, 0xC0, a); lab::put32(me, 0xC4, b); break;               // both match -> early exit
        default: lab::put32(me, 0xC4, b); break;                                       // only the second matches -> still an update (first differs)
        }
        if ((c.rng.u32() & 7) == 0) lab::put32(me, 0xC0, a ^ 1u);                      // off-by-one-bit neighbours of equality
        if ((c.rng.u32() & 7) == 0) lab::put32(me, 0xC4, b ^ 0x80000000u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(me, a, b); }, [&] { return h2::impl::ZFRAME_vf148(me, nullptr, a, b); });
    }
}
