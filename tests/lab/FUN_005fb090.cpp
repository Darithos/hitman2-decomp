// Differential test: FUN_005fb090 (0x005FB090): `call 0x005FB190` (__thiscall, bool in AL, plain RET); if AL != 0 return its EAX, else tail `jmp 0x005FAFA0` (__thiscall, plain RET). Both targets
// are mocked at their sites (0x005FB093 call, 0x005FB09F jmp). The first mock returns AL = 0 half of the time, with random upper bits; EAX is compared in full on both paths.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005fb090.cpp"

namespace {
uint32_t __fastcall MBool(void* self, void*) {
    lab::rec(0x005FB190, self);
    const uint32_t r = lab::ret32();
    return (r & 0x100u) ? (r & 0xFFFFFF00u) : r | 1u;                    // AL = 0 about half of the time, else non-zero
}
} // namespace

LAB_TEST(0x005FB090, 22, FUN_005fb090) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FB090;
    lab::CallMocks cm;
    cm.mock(0x005FB190, (void*)&MBool);
    cm.mock(0x005FAFA0, (void*)&lab::MockU32<0x005FAFA0>::fn);
    cm.sites({0x005FB093, 0x005FB09F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fb090(self, nullptr); });
    }
}
