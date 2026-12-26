// Differential test: ZTRACKLNKHM2_vf127 (0x00509790) against the original code. Both direct calls are mocked (tests/lab/callmock.h):
//   0x005097B0  destructor body, __thiscall(this), no stack args, plain RET (random EAX, ignored by the caller)
//   0x0043EE40  free, __cdecl(ptr): `push esi; call; add esp,4` (a __cdecl mock, the log shows the pointer; random EAX, ignored by the caller)
// The flags argument is a random dword: only bit 0 decides whether the free call happens. EAX must be `this` in all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTRACKLNKHM2_vf127.cpp"

namespace {
uint32_t __cdecl M43EE40(void* p) {
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00509790, 30, ZTRACKLNKHM2_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00509790;
    lab::CallMocks cm;
    cm.mock(0x005097B0, (void*)&lab::MockU32<0x005097B0>::fn);
    cm.mock(0x0043EE40, (void*)&M43EE40);
    cm.sites({0x00509793, 0x005097A0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZTRACKLNKHM2_vf127(self, nullptr, flags); });
    }
}
