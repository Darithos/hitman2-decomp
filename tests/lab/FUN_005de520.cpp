// Differential test: FUN_005de520 (0x005DE520, scalar deleting destructor, __thiscall, one stack argument, RET 4) against the original code. Both callees are mocked: 0x005D6260 (__thiscall, no
// stack argument, plain RET; the call log records ECX) and 0x005F4400 (operator_delete: __cdecl, one argument, ECX not read; the mock logs it). EAX = this is compared in full; the flag is random
// (the original tests only bit 0 of its low byte).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005de520.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x005F4400, nullptr, p); }
} // namespace

LAB_TEST(0x005DE520, 30, FUN_005de520) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005DE520;
    lab::CallMocks cm;
    cm.mock(0x005D6260, (void*)&lab::MockU32<0x005D6260>::fn);          // __thiscall, plain RET
    cm.mock(0x005F4400, (void*)&MDelete);                               // __cdecl
    cm.sites({0x005DE523, 0x005DE530});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = (c.rng.below(4) == 0) ? (c.rng.u32() & ~1u) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005de520(self, nullptr, flags); });
    }
}
