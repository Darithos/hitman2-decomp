// Differential test: ZDebugGeom_ctor (0x00439D40) against the original code. Lab v2: the base constructor 0x0043BAF0 (thiscall, 3 stack args), the allocator 0x004DFA10 (__cdecl, 1 stack
// arg, called three times: returns 0 about half of the time, else a non-zero pointer-like value) and the sub-object constructor 0x005ADE50 (thiscall, 2 stack args, called up to three times
// with (0x20, 7 / 10 / 17)) are mocked (callmock.h). The 0x005ADE50 mock returns a RANDOM EAX (the real one returns this), so storing the allocation result instead of the call result is
// caught. The base constructor mock fills the whole object. EAX = this (full 32 bits). The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZDebugGeom_ctor.cpp"

namespace {
uint32_t __cdecl MAlloc(uint32_t size) {
    lab::rec(0x004DFA10u, nullptr, size);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall M43BAF0(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x0043BAF0, self, a1, a2, a3);
    memset(self, static_cast<int>((lab::ret32() & 0x7F) | 0x80), 0x40);
    lab::put32(self, 0x18, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00439D40, 225, ZDebugGeom_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00439D40;
    lab::CallMocks cm;
    cm.mock(0x0043BAF0, (void*)&M43BAF0);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.sites({0x00439D6E, 0x00439D8A, 0x00439DA5, 0x00439DB8, 0x00439DD3, 0x00439DE6, 0x00439E01});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZDebugGeom_ctor(self, nullptr, a1, a2, a3); });
    }
}
