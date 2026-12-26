// Differential test: FUN_005d4660 (0x005D4660) against the original code (__thiscall, two stack arguments, the first unread, RET 8). EAX (= the created object or 0)
// compared in full; all blocks compared.
// Mocks:
//   0x005D4690 (__thiscall, plain RET, no stack argument; the SEH-framed factory): __fastcall mock logging ECX, returning 0 (a third of the time) or the address of
//     the test object `obj` (the real factory returns a new object or 0); the real code never runs;
//   slot 12 (+0x30) of obj's mock vtable: MockU32 with one stack argument (RET 4: the frame evidence, the real 0x005DF790 reads [esp+8] after one push), logs ECX
//     and the argument; its result is ignored by the original.
// a2 is 0 a third of the time (the skip path).
// Size 34 checked against the exe bytes with capstone: the last instruction is `ret 8` at 0x005D467F (3 bytes), 0x005D4682.. is nop padding.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d4660.cpp"

namespace {
uint32_t t5d4660_obj;
uint32_t __fastcall t5d4660_MNew(void* self, void*) {
    lab::rec(0x005D4690u, self);
    return (lab::ret32() % 3 == 0) ? 0u : t5d4660_obj;
}
} // namespace

LAB_TEST(0x005D4660, 34, FUN_005d4660) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005D4660;
    lab::CallMocks cm;
    cm.mock(0x005D4690, (void*)&t5d4660_MNew);
    cm.sites({0x005D4661});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(12, (void*)&lab::MockU32<12, uint32_t>::fn);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0x20];
    t5d4660_obj = (uint32_t)(uintptr_t)obj;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int k = 0; k < 4000; ++k) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = (c.rng.below(3) == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_005d4660(self, nullptr, a1, a2); });
    }
}
