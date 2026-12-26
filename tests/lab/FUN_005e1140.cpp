// Differential test: FUN_005e1140 (0x005E1140, scalar deleting destructor, __thiscall, one stack argument, RET 4) against the original code. Both callees are mocked: 0x005E1160 (__thiscall, no
// stack argument, plain RET; the call log records ECX) and 0x005F4400 (operator_delete: __cdecl, one argument, ECX not read; the mock logs it). EAX = this is compared in full; the flag is random
// (the original tests only bit 0 of its low byte).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e1140.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x005F4400, nullptr, p); }
} // namespace

LAB_TEST(0x005E1140, 30, FUN_005e1140) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E1140;
    lab::CallMocks cm;
    cm.mock(0x005E1160, (void*)&lab::MockU32<0x005E1160>::fn);          // __thiscall, plain RET
    cm.mock(0x005F4400, (void*)&MDelete);                               // __cdecl
    cm.sites({0x005E1143, 0x005E1150});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = (c.rng.below(4) == 0) ? (c.rng.u32() & ~1u) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005e1140(self, nullptr, flags); });
    }
}
