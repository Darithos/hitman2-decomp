// Differential test: FUN_005b0ae0 (0x005B0AE0, __thiscall, RET 12) against the original code. The only call (site 0x005B0AF3, 0x005B0F80: __thiscall, 5 stack arguments, RET 20) is mocked; it
// logs ECX and every argument, the string pointers by value, and returns a random
// full EAX that must come back unchanged (compared in full). Names, values and extra arguments are random 32-bit words (never dereferenced).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b0ae0.cpp"

namespace {

} // namespace

LAB_TEST(0x005B0AE0, 27, FUN_005b0ae0) {
    typedef uint32_t(__thiscall* Fn)(void*, const char*, const char*, uint32_t);
    const Fn original = (Fn)0x005B0AE0;
    lab::CallMocks cm;
    cm.mock(0x005B0F80, (void*)&lab::MockU32<0x005B0F80, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005B0AF3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const char* const name = reinterpret_cast<const char*>(static_cast<uintptr_t>(c.rng.u32()));
        const char* const value = reinterpret_cast<const char*>(static_cast<uintptr_t>(c.rng.u32()));
        const uint32_t extra = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name, value, extra); }, [&] { return h2::impl::FUN_005b0ae0(self, nullptr, name, value, extra); });
    }
}
