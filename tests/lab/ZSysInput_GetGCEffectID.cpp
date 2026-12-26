// Differential test: ZSysInput_GetGCEffectID (0x00410A90, register-less: RET 8, first stack argument unused, second = the name pointer) against the original. The seven calls of the wildcard
// matcher 0x005B2020 (sites 0x00410A9C, AB5, ACE, AE7, B00, B19, B32; ECX = name, EDX = pattern, plain RET) are mocked with a __fastcall(ecx, edx) that logs both and returns 0 about a third of
// the time (so every one of the seven exits is taken) else non-zero. EAX compared in full (the 7 / 0 tail is `neg ; sbb ; and ; add`).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSysInput_GetGCEffectID.cpp"

namespace {
uint32_t __fastcall tst_Match(uint32_t ecxIn, uint32_t edxIn) {
    lab::rec(0x005B2020u, nullptr, ecxIn, edxIn);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (r | 1u);
}
} // namespace

LAB_TEST(0x00410A90, 181, ZSysInput_GetGCEffectID) {
    typedef uint32_t(__stdcall * Fn)(uint32_t, const void*);
    const Fn original = (Fn)0x00410A90;
    lab::CallMocks cm;
    cm.mock(0x005B2020, (void*)&tst_Match);
    cm.sites({0x00410A9C, 0x00410AB5, 0x00410ACE, 0x00410AE7, 0x00410B00, 0x00410B19, 0x00410B32});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t name_[16];
    lab::Scene sc;
    sc.add(name_, sizeof name_);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, name_, sizeof name_);
        const void* s = name_;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(0u, s); }, [&] { return h2::impl::ZSysInput_GetGCEffectID(nullptr, nullptr, 0u, s); });
    }
}
