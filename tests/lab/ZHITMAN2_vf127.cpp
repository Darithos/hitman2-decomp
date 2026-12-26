// Differential test: ZHITMAN2_vf127 (0x00511B70) against the original code. Both direct calls are mocked (tests/lab/callmock.h):
//  * 0x00511B90 (__thiscall destructor body, no stack args) is logged with its `this`; its EAX is random and must NOT reach the result;
//  * 0x0043EE40 (__cdecl free, 1 stack argument, popped by the caller) is a __cdecl mock that logs its argument and returns a random EAX (also not the result).
// The result (EAX) is `this`, compared as the full 32 bits. The flag argument is random in all 32 bits: only bit 0 decides whether the free runs.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_vf127.cpp"

namespace {
uint32_t __cdecl M43EE40(void* p) {
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00511B70, 30, ZHITMAN2_vf127) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00511B70;
    lab::CallMocks cm;
    cm.mock(0x00511B90, (void*)&lab::MockU32<0x00511B90>::fn);
    cm.mock(0x0043EE40, (void*)&M43EE40);
    cm.sites({0x00511B73, 0x00511B80});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t flags = c.rng.u32();
        if (i & 1) flags |= 1u; else flags &= ~1u;                                    // both sides of `test byte [esp+8],1`
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZHITMAN2_vf127(self, nullptr, flags); });
    }
}
