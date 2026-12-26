// Differential test: ZItemContainer_vf127 (0x00478DC0) against the original code (scalar deleting destructor).
// Direct calls 0x00478DE0 (thiscall, no args) and 0x0043EE40 (cdecl free, 1 arg) are mocked (callmock.h).
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemContainer_vf127.cpp"

static void __cdecl M0043EE40(uint32_t p) { lab::rec(0x0043EE40, nullptr, p); }   // cdecl callee: the caller pops the argument

LAB_TEST(0x00478DC0, 30, ZItemContainer_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00478DC0;
    lab::CallMocks cm;
    cm.mock(0x00478DE0, (void*)&lab::MockU32<0x00478DE0>::fn);                  // destructor body: thiscall, no stack args
    cm.mock(0x0043EE40, (void*)&M0043EE40);
    cm.sites({0x00478DC3, 0x00478DD0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t special[] = {0u, 1u, 2u, 0x100u, 0x101u, 0xFEu, 0xFFu, 0xFFFFFF00u, 0xFFFFFF01u, 0x80000001u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.below(3) == 0 ? c.rng.u32() : special[c.rng.below(sizeof special / sizeof special[0])];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); },
                  [&] { return h2::impl::ZItemContainer_vf127(self, nullptr, flags); });
    }
}
