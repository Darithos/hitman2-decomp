// Differential test: FUN_00539010 (0x00539010, RET 4) against the original code. Both callees are mocked: 0x0040D7D0 (__thiscall, NO stack argument, plain RET; logs ECX = rec[0x10]) and
// 0x005390C0 (__thiscall, 3 stack arguments, RET 0xC; logs ECX and the three arguments: (rec+0x14, handle result, rec[0])). The full EAX (= the second mock's result) is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00539010.cpp"

LAB_TEST(0x00539010, 36, FUN_00539010) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00539010;
    lab::CallMocks cm;
    cm.mock(0x0040D7D0, (void*)&lab::MockU32<0x0040D7D0>::fn);
    cm.mock(0x005390C0, (void*)&lab::MockU32<0x005390C0, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0053901E, 0x0053902A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t rec[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, rec); }, [&] { return h2::impl::FUN_00539010(self, nullptr, rec); });
    }
}
