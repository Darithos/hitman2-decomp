// Differential test: FUN_00405c10 (0x00405C10) against the original code. 0x00403CF0 (__thiscall, no argument) and 0x004029D0 (operator_delete: __cdecl, one stack argument, the caller pops it)
// are mocked; `flags` bit 0 is random with random upper bits (only bit 0 counts). Result = this.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00405c10.cpp"

namespace {
uint32_t __cdecl MDel(void* p) {                       // 0x004029D0: __cdecl(void*)
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
}

LAB_TEST(0x00405C10, 30, FUN_00405c10) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00405C10;
    lab::CallMocks cm;
    cm.mock(0x00403CF0, (void*)&lab::MockU32<0x00403CF0>::fn);
    cm.mock(0x004029D0, (void*)&MDel);
    cm.sites({0x00405C13, 0x00405C20});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_00405c10(self, nullptr, flags); });
    }
}
