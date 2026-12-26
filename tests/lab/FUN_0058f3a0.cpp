// Differential test: FUN_0058f3a0 (0x0058F3A0, scalar deleting destructor) against the original code. Both callees are mocked: 0x0058F3C0 (__thiscall, no stack argument; the call log
// records ECX) and 0x004029D0 (operator_delete, __cdecl, one argument; the mock logs it). EAX (this) is compared in full; the flag bit 0 is driven both ways (and only the low byte counts).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0058f3a0.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x004029D0, nullptr, p); }
} // namespace

LAB_TEST(0x0058F3A0, 30, FUN_0058f3a0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0058F3A0;
    lab::CallMocks cm;
    cm.mock(0x0058F3C0, (void*)&lab::MockU32<0x0058F3C0>::fn);          // __thiscall, plain RET
    cm.mock(0x004029D0, (void*)&MDelete);                               // __cdecl
    cm.sites({0x0058F3A3, 0x0058F3B0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        uint32_t flags = c.rng.u32();
        switch (i & 7) {
            case 0: flags = 0; break;
            case 1: flags = 1; break;
            case 2: flags = 0xFFFFFFFEu; break;
            case 3: flags = 0xFFFFFFFFu; break;
            case 4: flags = 0x00000100u; break;                         // bit 8 only: a byte test must NOT see it
            case 5: flags = 0x00000101u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_0058f3a0(self, nullptr, flags); });
    }
}
