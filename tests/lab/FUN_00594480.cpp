// Differential test: FUN_00594480 (0x00594480, __thiscall, no stack argument, plain RET) against the original code. Four direct callees are mocked (arity from their own RET n):
// 0x00598240 (ECX = wheel record, out pointer to the 12-byte stack local, RET 4; sites 0x005944A8 / 0x005944F8): the mock FILLS the local with three scripted dwords and logs ECX only (the
// pointer is a stack address); 0x005941D0 (ECX = this, the local pointer, RET 4; sites 0x005944B4 / 0x00594504): logs ECX and the three local dwords BY VALUE and rewrites v[1] with a scripted
// value (the original reads v[1] AFTER this call); 0x00596D60 / 0x00596BC0 (ECX = element, one stack argument = v[1], RET 4; sites 0x005944C0 / 0x00594510). Wheel counts [this+0x88] /
// [this+0x8C] take -2..4. EAX = the last read of [this+0x8C], compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00594480.cpp"

namespace {
uint32_t __fastcall t4480_M598240(void* self, void*, uint32_t* out) {
    lab::rec(0x00598240, self);
    out[0] = lab::ret32();
    out[1] = lab::ret32();
    out[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall t4480_M5941D0(void* self, void*, uint32_t* v) {
    lab::rec(0x005941D0, self, v[0], v[1], v[2]);
    v[1] = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00594480, 177, FUN_00594480) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00594480;
    lab::CallMocks cm;
    cm.mock(0x00598240, (void*)&t4480_M598240);
    cm.mock(0x005941D0, (void*)&t4480_M5941D0);
    cm.mock(0x00596D60, (void*)&lab::MockU32<0x00596D60, uint32_t>::fn);
    cm.mock(0x00596BC0, (void*)&lab::MockU32<0x00596BC0, uint32_t>::fn);
    cm.sites({0x005944A8, 0x005944B4, 0x005944C0, 0x005944F8, 0x00594504, 0x00594510});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 0x88, (uint32_t)((int32_t)c.rng.below(7) - 2));
        lab::put32(self, 0x8C, (uint32_t)((int32_t)c.rng.below(7) - 2));
        if (c.rng.below(16) == 0) lab::put32(self, 0x8C, 0x80000000u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00594480(self, nullptr); });
    }
}
