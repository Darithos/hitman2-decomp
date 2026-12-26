// Differential test: FUN_005e69e0 (0x005E69E0, __thiscall(a1, a2, stk), RET 12): empties the record stack at stk (kind-4 records get vf10 called on their object), calls a1.vf23(&n) (the mock stores
// the count 0..3 through the pointer it receives, 4 bytes, and logs nothing about the pointer itself), then 0x005EAD10 (site 0x005E6A48, __thiscall, three stack arguments) per entry.
// EAX = n. Record destructor slot 10 has a mock vtable (no argument).
#include "lab.h"
#include "callmock.h"
#include "h2/mem.h"
#include "../../src/engine/FUN_005e69e0.cpp"

namespace {
uint32_t __fastcall T5E69E0Vf23(void* self, void*, uint32_t p) {
    lab::rec(23, self);
    const uint32_t n = lab::ret32() % 4;
    std::memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), &n, 4);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E69E0, 126, FUN_005e69e0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, void*);
    const Fn original = (Fn)0x005E69E0;
    lab::CallMocks cm;
    cm.mock(0x005EAD10, (void*)&lab::MockU32<0x005EAD10, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005E6A48});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtE;
    vtE.set(10, (void*)&lab::MockU32<10>::fn);
    lab::MockVT vtA;
    vtA.set(23, (void*)&T5E69E0Vf23);
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t a1[0x10];
    alignas(16) uint8_t stk[0x10];
    alignas(16) uint8_t recs[8][8];
    alignas(16) uint8_t objs[3][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    sc.add(stk, sizeof stk);
    sc.add(recs, sizeof recs);
    sc.add(objs, sizeof objs);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        lab::fill(c.rng, stk, sizeof stk);
        lab::fill(c.rng, recs, sizeof recs);
        lab::fill(c.rng, objs, sizeof objs);
        lab::putp(a1, 0, vtA.slot);
        for (int k = 0; k < 3; ++k) lab::putp(objs[k], 0, vtE.slot);
        lab::putp(stk, 0, recs);
        h2::wr<uint32_t>(stk, 8, c.rng.below(5));            // 0..4 (up to 4 pushes later: base + 8*(count..) stays in recs[8])
        for (int k = 0; k < 8; ++k) {
            recs[k][4] = (c.rng.below(2) == 0) ? 4 : (uint8_t)c.rng.below(4);
            if (recs[k][4] == 4) lab::putp(recs[k], 0, objs[c.rng.below(3)]);
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, stk); }, [&] { return h2::impl::FUN_005e69e0(self, nullptr, a1, a2, stk); });
    }
}
