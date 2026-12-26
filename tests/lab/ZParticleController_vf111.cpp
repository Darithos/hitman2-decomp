// Differential test: ZParticleController_vf111 (0x004468C0) against the original code. Lab v2: the direct call 0x0043C870 (a thunk to this.vf19(src): __thiscall, 1 stack arg,
// RET 4) is mocked; the virtual call src->vf115(0x002000E4) (vtable slot 115, RET 4) is a vtable mock.
// * The slot-115 mock returns a full scripted EAX: AL == 0 with random upper bits, exactly 0, or a non-zero AL with random upper bits (the whole EAX is compared).
// * The 0x0043C870 mock randomly switches the vtable pointer of `src` between two mock tables (slot 115 logs a different id in each): the original reads the vtable
//   AFTER that call, so a version that read it earlier is caught. The same test also runs with src == this (aliasing).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZParticleController_vf111.cpp"

namespace {
lab::MockVT* g_vtA = nullptr;
lab::MockVT* g_vtB = nullptr;

template <unsigned LOG> uint32_t __fastcall Mock115(void* self, void*, uint32_t id) {
    lab::rec(LOG, self, id);
    const uint32_t k = lab::ret32();
    const uint32_t r = lab::ret32();
    switch (k & 3) {
        case 0: return r & 0xFFFFFF00u;                       // AL == 0, junk in bits 8..31: the original returns all of it
        case 1: return 0u;
        case 2: return r | 1u;                                // AL != 0
        default: return (r & 0xFFFFFF00u) | (1u + (r & 0x7Fu));
    }
}
uint32_t __fastcall Mock43C870(void* self, void*, void* src) {
    lab::rec(0x0043C870, self, src);
    lab::putp(src, 0, (lab::ret32() & 1) ? g_vtB->slot : g_vtA->slot);          // the vtable of src changes during the call
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004468C0, 30, ZParticleController_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004468C0;
    lab::MockVT vtA, vtB;
    vtA.set(115, (void*)&Mock115<115>);
    vtB.set(115, (void*)&Mock115<0x1115>);
    g_vtA = &vtA;
    g_vtB = &vtB;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&Mock43C870);
    cm.sites({0x004468C6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t selfBuf[0x40];
    alignas(16) uint8_t srcBuf[0x40];
    lab::Scene sc;
    sc.add(selfBuf, sizeof selfBuf);
    sc.add(srcBuf, sizeof srcBuf);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, selfBuf, sizeof selfBuf);
        lab::fill(c.rng, srcBuf, sizeof srcBuf);
        void* const self = selfBuf;
        void* const src = ((c.rng.u32() & 7) == 0) ? static_cast<void*>(selfBuf) : static_cast<void*>(srcBuf);
        lab::putp(src, 0, c.rng.coin() ? vtA.slot : vtB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::ZParticleController_vf111(self, nullptr, src); });
    }
    g_vtA = g_vtB = nullptr;
}
