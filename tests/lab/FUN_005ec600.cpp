// Differential test: FUN_005ec600 (0x005EC600, scalar deleting destructor) against the original code. Both callees are mocked: 0x005EC620 (__thiscall, no stack argument; the call log
// records ECX) and 0x005F4400 (operator_delete, __cdecl, one argument; the mock logs it). EAX = this is compared in full; the flag bit 0 is driven both ways.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ec600.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x005F4400, nullptr, p); }
} // namespace

LAB_TEST(0x005EC600, 30, FUN_005ec600) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005EC600;
    lab::CallMocks cm;
    cm.mock(0x005EC620, (void*)&lab::MockU32<0x005EC620>::fn);          // __thiscall, plain RET
    cm.mock(0x005F4400, (void*)&MDelete);                               // __cdecl
    cm.sites({0x005EC603, 0x005EC610});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005ec600(self, nullptr, flags); });
    }
}
