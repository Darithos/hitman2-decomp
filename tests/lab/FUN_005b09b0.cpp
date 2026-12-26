// Differential test: FUN_005b09b0 (0x005B09B0, __thiscall, RET 12) against the original code. The only call (site 0x005B09C3, 0x005B0F80: __thiscall, 5 stack arguments, RET 20) is mocked; it
// logs ECX and every argument, the value BEHIND the pointer argument (the original passes the address of its own argument slot, ours the address of a local: compared by value), and returns a random
// full EAX that must come back unchanged (compared in full). Names, values and extra arguments are random 32-bit words (never dereferenced).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b09b0.cpp"

namespace {
uint32_t __fastcall MCallee(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3, const uint32_t* p, uint32_t a5) {
    lab::rec(0x005B0F80, self, a1, a2, a3, *p, a5);              // the value BEHIND the pointer (the original's pointer is into its own argument area)
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B09B0, 27, FUN_005b09b0) {
    typedef uint32_t(__thiscall* Fn)(void*, const char*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B09B0;
    lab::CallMocks cm;
    cm.mock(0x005B0F80, (void*)&MCallee);
    cm.sites({0x005B09C3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const char* const name = reinterpret_cast<const char*>(static_cast<uintptr_t>(c.rng.u32()));
        const uint32_t value = c.rng.below(4) == 0 ? 0x1234567u : c.rng.u32();
        const uint32_t extra = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name, value, extra); }, [&] { return h2::impl::FUN_005b09b0(self, nullptr, name, value, extra); });
    }
}
