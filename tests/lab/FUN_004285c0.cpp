// Differential test: FUN_004285c0 (0x004285C0) against the original code: `mov ecx,[ecx] ; jmp 0x005B0670` (__thiscall, one stack argument popped by the target's RET 4). The target is mocked at the
// jmp site (0x004285C2): `__fastcall(ecx, edx, a1)`, logs ECX (= *this) and the argument and returns a random full EAX. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004285c0.cpp"

LAB_TEST(0x004285C0, 7, FUN_004285c0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004285C0;
    lab::CallMocks cm;
    cm.mock(0x005B0670, (void*)&lab::MockU32<0x005B0670, uint32_t>::fn);
    cm.sites({0x004285C2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const a1 = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_004285c0(self, nullptr, a1); });
    }
}
