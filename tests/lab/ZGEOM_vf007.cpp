// Differential test: ZGEOM_vf007 (0x0043BC70) against the original code. Lab v2: the call to 0x005BBFA0 (__thiscall, 2 stack args, result in EAX) is mocked.
// EAX has three sources (the caller's entry EAX, 0, the call result): the original is called through lab::EaxThunk with a random entry EAX and all 32 bits are compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZGEOM_vf007.cpp"

LAB_TEST(0x0043BC70, 32, ZGEOM_vf007) {
    typedef uint32_t(__thiscall * Fn)(void*);                        // plain RET
    lab::EaxThunk th(0x0043BC70);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0043BC8A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], o[2][0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o[0], sizeof o[0]);
    sc.add(o[1], sizeof o[1]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o[0], sizeof o[0]);
        lab::fill(c.rng, o[1], sizeof o[1]);
        uint8_t* const obj = o[c.rng.u32() & 1];
        lab::putp(self, 8, obj);
        uint32_t flags = lab::get32(obj, 0x3C) & ~0x40040000u;       // none of the tested bits ...
        switch (i & 3) {
            case 0: break;
            case 1: flags |= 0x40000000u; break;                     // ... only the high one ...
            case 2: flags |= 0x00040000u; break;                     // ... only the low one ...
            default: flags |= 0x40040000u; break;                    // ... both
        }
        lab::put32(obj, 0x3C, flags);
        if (c.rng.below(3) == 0) lab::put32(obj, 0x6C, 0);
        const uint32_t k = c.rng.u32();                              // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGEOM_vf007(self, k); });
    }
}
