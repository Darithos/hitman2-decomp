// Differential test: FUN_005d4700 (0x005D4700, scalar deleting destructor) against the original code. The destructor body 0x005D4720 (__thiscall, no stack argument, plain RET, logs ECX)
// and the free 0x005F4400 (__cdecl, one argument, the caller pops it) are mocked. EAX = this is compared in full; the flag bit 0 is driven both ways (and bit 8 alone: a byte test must not see it).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d4700.cpp"

namespace {
uint32_t __cdecl M5F4400(void* p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005D4700, 30, FUN_005d4700) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005D4700;
    lab::CallMocks cm;
    cm.mock(0x005D4720, (void*)&lab::MockU32<0x005D4720>::fn);
    cm.mock(0x005F4400, (void*)&M5F4400);
    cm.sites({0x005D4703, 0x005D4710});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        uint32_t flags = c.rng.u32();
        switch (i & 7) {
            case 0: flags = 0; break;
            case 1: flags = 1; break;
            case 2: flags = 0xFFFFFFFEu; break;
            case 3: flags = 0xFFFFFFFFu; break;
            case 4: flags = 0x00000100u; break;
            case 5: flags = 0x00000101u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005d4700(self, nullptr, flags); });
    }
}
