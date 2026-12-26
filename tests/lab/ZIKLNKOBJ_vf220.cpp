// Differential test: ZIKLNKOBJ_vf220 (0x004706E0) against the original code. Lab v2: the direct callee 0x00613A10 is mocked (tests/lab/callmock.h):
// __thiscall (ECX = this->0x6C), 4 stack args (RET 0x10) = (a2, &buf, a1, this). The mock logs ECX, a2, a1 and this (the argument ORDER is checked) and writes scripted bytes into the
// whole 12-byte frame region the original reserves for buf (R2: a smaller local array in the reimplementation would corrupt the stack); the buffer pointer itself is a stack address
// and differs between the runs, so it is not logged. Random full EAX result (0 / only-AL / only-upper-bits / random): the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf220.cpp"

namespace {
uint32_t __fastcall M613A10(void* ecxv, void*, uint32_t a2, uint32_t* buf, uint32_t a1, void* thisv) {
    lab::rec(0x00613A10, ecxv, a2, a1, thisv);
    buf[0] = lab::ret32();
    buf[1] = lab::ret32();
    buf[2] = lab::ret32();                                          // the whole 12 byte region
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 0;
        case 1: return r & 0xFFu;
        case 2: return r & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
} // namespace

LAB_TEST(0x004706E0, 33, ZIKLNKOBJ_vf220) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004706E0;
    lab::CallMocks cm;
    cm.mock(0x00613A10, (void*)&M613A10);
    cm.sites({0x004706F6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZIKLNKOBJ_vf220(self, nullptr, a1, a2); });
    }
}
