// Differential test: FUN_005673f0 (0x005673F0, scalar deleting destructor) against the original code. Both callees are mocked: 0x00567410 (__thiscall, no stack argument; the call log
// records ECX) and 0x004029D0 (operator_delete, __cdecl, one argument; the mock logs it). EAX = this is compared in full; the flag bit 0 is driven both ways.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005673f0.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x004029D0, nullptr, p); }
} // namespace

LAB_TEST(0x005673F0, 30, FUN_005673f0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005673F0;
    lab::CallMocks cm;
    cm.mock(0x00567410, (void*)&lab::MockU32<0x00567410>::fn);          // __thiscall, plain RET
    cm.mock(0x004029D0, (void*)&MDelete);                               // __cdecl
    cm.sites({0x005673F3, 0x00567400});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t flags = c.rng.u32();
        if ((i & 7) == 0) flags = 0x100u; else if ((i & 7) == 1) flags = 1u; else if ((i & 7) == 2) flags = 0xFFFFFFFEu;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005673f0(self, nullptr, flags); });
    }
}
