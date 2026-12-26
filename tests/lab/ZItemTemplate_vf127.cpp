// Differential test: ZItemTemplate_vf127 (0x00472B10) against the original code. Both direct callees are mocked (tests/lab/callmock.h):
//   0x00472B30  __thiscall, no stack args (result ignored by the original)
//   0x0043EE40  __cdecl, 1 stack arg (the caller pops it; result ignored by the original)
// EAX must be `this` on both paths (flag bit 0 set / clear), compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemTemplate_vf127.cpp"

static uint32_t __cdecl ZItemTemplate_vf127_M43EE40(uint32_t a) {
    lab::rec(0x0043EE40, nullptr, a);
    return lab::ret32();                                                 // junk in EAX: the original must overwrite it with `this`
}

LAB_TEST(0x00472B10, 30, ZItemTemplate_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00472B10;
    lab::CallMocks cm;
    cm.mock(0x00472B30, (void*)&lab::MockVoid<0x00472B30>::fn);          // leaves EAX undefined on purpose: the original's `mov eax,esi` must win
    cm.mock(0x0043EE40, (void*)&ZItemTemplate_vf127_M43EE40);
    cm.sites({0x00472B13, 0x00472B20});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t flags = c.rng.u32();
        switch (i & 7) {                                                 // make sure both outcomes of the bit-0 test and bit-0-only values show up
            case 0: flags = 1; break;
            case 1: flags = 0; break;
            case 2: flags = 0x100; break;                                // bit 0 clear, other bits set
            case 3: flags = 0xFFFFFFFE; break;
            case 4: flags = 0xFFFFFFFF; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZItemTemplate_vf127(self, nullptr, flags); });
    }
}
