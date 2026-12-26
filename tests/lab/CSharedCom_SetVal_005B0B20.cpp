// Differential test: CSharedCom_SetVal_005B0B20 (0x005B0B20, __thiscall, RET 8) against the original code. The only call (site 0x005B0B2E, 0x005B10B0: __thiscall, 4 stack arguments, RET 16) is mocked; it
// logs ECX and every argument, the string pointers by value, and returns a random
// full EAX that must come back unchanged (compared in full). Names, values and extra arguments are random 32-bit words (never dereferenced).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CSharedCom_SetVal_005B0B20.cpp"

namespace {

} // namespace

LAB_TEST(0x005B0B20, 22, CSharedCom_SetVal_005B0B20) {
    typedef uint32_t(__thiscall* Fn)(void*, const char*, const char*);
    const Fn original = (Fn)0x005B0B20;
    lab::CallMocks cm;
    cm.mock(0x005B10B0, (void*)&lab::MockU32<0x005B10B0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005B0B2E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const char* const name = reinterpret_cast<const char*>(static_cast<uintptr_t>(c.rng.u32()));
        const char* const value = reinterpret_cast<const char*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name, value); }, [&] { return h2::impl::CSharedCom_SetVal_005B0B20(self, nullptr, name, value); });
    }
}
