// Differential test: ZIKLNKOBJ_vf246 (0x004709D0) against the original code. Lab v2: the direct callee 0x004722C0 is mocked (tests/lab/callmock.h): __thiscall, ECX = this->0x1F5,
// no stack args, plain RET; it logs ECX and returns a random full EAX (0 / only-AL / only-upper-bits / random). The original ends in `mov al,1`, so the upper 24 bits of the result are
// the callee's: the full EAX is compared. The four stack arguments (RET 0x10) are random and unused.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf246.cpp"

namespace {
uint32_t __fastcall M4722C0(void* ecxv, void*) {
    lab::rec(0x004722C0, ecxv);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 0;
        case 1: return r & 0xFFu;
        case 2: return r & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
} // namespace

LAB_TEST(0x004709D0, 16, ZIKLNKOBJ_vf246) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004709D0;
    lab::CallMocks cm;
    cm.mock(0x004722C0, (void*)&M4722C0);
    cm.sites({0x004709D6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::ZIKLNKOBJ_vf246(self, nullptr, a1, a2, a3, a4); });
    }
}
