// Differential test: ZBoneParticle_dtor_ZBoneParticle (0x0042CF10, scalar deleting destructor) against the original code. Both callees are mocked: 0x0042CF30 (__thiscall, no stack
// argument, plain RET; the call log records ECX) and 0x0043EE40 (operator-delete style helper, __cdecl, one argument; the mock logs it). EAX = this is compared in full; the flag bit 0 is driven
// both ways (the high bits of the flag are random, the original tests only bit 0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoneParticle_dtor_ZBoneParticle.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x0043EE40, nullptr, p); }
} // namespace

LAB_TEST(0x0042CF10, 30, ZBoneParticle_dtor_ZBoneParticle) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042CF10;
    lab::CallMocks cm;
    cm.mock(0x0042CF30, (void*)&lab::MockU32<0x0042CF30>::fn);          // __thiscall, plain RET (chain: 0x00455150 -> 0x0043BB50, plain RET)
    cm.mock(0x0043EE40, (void*)&MDelete);                               // __cdecl, plain RET
    cm.sites({0x0042CF13, 0x0042CF20});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZBoneParticle_dtor_ZBoneParticle(self, nullptr, flags); });
    }
}
