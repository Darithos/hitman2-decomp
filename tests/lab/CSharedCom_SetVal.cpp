// Differential test: CSharedCom_SetVal (0x005B0A10, __thiscall, RET 8) against the original code. The only call (site 0x005B0A1E, 0x005B10B0: __thiscall, 4 stack arguments, RET 16) is mocked; it
// logs ECX and every argument, the value BEHIND the pointer argument (the original passes the address of its own argument slot, ours the address of a local: compared by value), and returns a random
// full EAX that must come back unchanged (compared in full). Names, values and extra arguments are random 32-bit words (never dereferenced).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CSharedCom_SetVal.cpp"

namespace {
uint32_t __fastcall MCallee(void* self, void*, uint32_t a1, uint32_t a2, const uint32_t* p, uint32_t a4) {
    lab::rec(0x005B10B0, self, a1, a2, *p, a4);                  // the value BEHIND the pointer (the original's pointer is into its own argument area)
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B0A10, 22, CSharedCom_SetVal) {
    typedef uint32_t(__thiscall* Fn)(void*, const char*, int32_t);
    const Fn original = (Fn)0x005B0A10;
    lab::CallMocks cm;
    cm.mock(0x005B10B0, (void*)&MCallee);
    cm.sites({0x005B0A1E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const char* const name = reinterpret_cast<const char*>(static_cast<uintptr_t>(c.rng.u32()));
        const int32_t value = static_cast<int32_t>(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name, value); }, [&] { return h2::impl::CSharedCom_SetVal(self, nullptr, name, value); });
    }
}
