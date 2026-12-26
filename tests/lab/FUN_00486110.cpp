// Differential test: FUN_00486110 (0x00486110) against the original code. __thiscall, one stack argument (an object), RET 4. Global fixture g_pSysInterface (lab::SysIf); 0x00424310 (__thiscall on
// [sys+0x98], 1 arg, mocked at 0x00486124; zero about half of the time, full EAX); virtual slot 70 of the object a1 (3 stack args: word, address of the out local, 0; RET 12; [vt+0x118]) writes the
// out-parameter in about half the cases (a random value or 0) and logs ECX and its by-value arguments. EAX = (r & 0xFFFFFF00) | (r != 0), compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00486110.cpp"

namespace {
uint32_t __fastcall sri86110_M70(void* self, void*, uint32_t w, uint32_t* p, uint32_t z) {
    lab::rec(70, self, w, z);
    const uint32_t k = lab::ret32();
    if (k & 1u) *p = (k & 2u) ? 0u : lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00486110, 69, FUN_00486110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00486110;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockZ<0x00424310, uint32_t>::fn);
    cm.sites({0x00486124});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(70, (void*)&sri86110_M70);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::FUN_00486110(self, nullptr, obj); });
    }
}
