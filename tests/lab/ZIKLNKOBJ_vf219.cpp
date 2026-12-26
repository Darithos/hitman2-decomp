// Differential test: ZIKLNKOBJ_vf219 (0x004706C0) against the original code. Lab v2: the direct callee 0x00613A10 is mocked (tests/lab/callmock.h):
// __thiscall (ECX = this->0x6C) with 4 stack args (RET 0x10); the mock logs ECX and all four arguments (so the argument ORDER a2, a3, a1, this is checked) and returns a random full
// EAX (0 / only-AL-set / only-upper-bits / random), which the original leaves in EAX: the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf219.cpp"

namespace {
uint32_t __fastcall M613A10(void* ecxv, void*, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    lab::rec(0x00613A10, ecxv, arg0, arg1, arg2, arg3);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 0;
        case 1: return r & 0xFFu;
        case 2: return r & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
} // namespace

LAB_TEST(0x004706C0, 27, ZIKLNKOBJ_vf219) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004706C0;
    lab::CallMocks cm;
    cm.mock(0x00613A10, (void*)&M613A10);
    cm.sites({0x004706D3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZIKLNKOBJ_vf219(self, nullptr, a1, a2, a3); });
    }
}
