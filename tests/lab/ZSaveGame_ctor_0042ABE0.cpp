// Differential test: ZSaveGame_ctor_0042ABE0 (0x0042ABE0) against the original code. Direct calls mocked (callmock.h):
//  * 0x0042AD60 (thiscall, 2 args, RET 8): does what the real SetBufferRange does ([this+0x10] = a, [this+0x14] = b), so the post-state shows the call happened on `this`;
//  * 0x004DFA10 (cdecl allocator, 1 arg): returns 0 about half of the time, else a fake pointer (never dereferenced: the object helper constructor is mocked too);
//  * 0x005B0570 (thiscall, 3 args, RET 12): returns a RANDOM value (the real one returns this), the constructor must store that call result at +4 (not the allocation result).
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSaveGame_ctor_0042ABE0.cpp"

namespace {
uint32_t __fastcall M42AD60(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x0042AD60, self, a, b);
    lab::put32(self, 0x10, a);
    lab::put32(self, 0x14, b);
    return lab::ret32();
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
} // namespace

LAB_TEST(0x0042ABE0, 142, ZSaveGame_ctor_0042ABE0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0042ABE0;
    lab::CallMocks cm;
    cm.mock(0x0042AD60, (void*)&M42AD60);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005B0570, (void*)&lab::MockU32<0x005B0570, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0042AC13, 0x0042AC1A, 0x0042AC46});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x48];                        // object is 0x24 bytes; the tail and a second object are guards (EAX must follow ECX)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t buf = c.rng.u32(), size = (c.rng.u32() & 3) == 0 ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, buf, size); }, [&] { return h2::impl::ZSaveGame_ctor_0042ABE0(self, nullptr, buf, size); });
    }
}
