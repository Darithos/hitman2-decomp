// Differential test: FUN_004bbeb0 (0x004BBEB0, scalar deleting destructor, __thiscall, RET 4) against the original code. Both callees are mocked: 0x004BBED0 (the destructor-body thunk,
// __thiscall, no stack argument; the call log records ECX) and 0x0043EE40 (the free, __cdecl, one argument; the mock logs it). EAX = this is compared in full; the flag bit 0 is driven both ways
// (bit 8 only must NOT free: a byte test).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004bbeb0.cpp"

namespace {
void __cdecl MFree(void* p) { lab::rec(0x0043EE40, nullptr, p); }
} // namespace

LAB_TEST(0x004BBEB0, 30, FUN_004bbeb0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BBEB0;
    lab::CallMocks cm;
    cm.mock(0x004BBED0, (void*)&lab::MockU32<0x004BBED0>::fn);          // __thiscall, plain RET
    cm.mock(0x0043EE40, (void*)&MFree);                                 // __cdecl
    cm.sites({0x004BBEB3, 0x004BBEC0});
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
            case 4: flags = 0x00000100u; break;
            case 5: flags = 0x00000101u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_004bbeb0(self, nullptr, flags); });
    }
}
