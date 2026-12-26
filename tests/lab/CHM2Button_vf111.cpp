// Differential test: CHM2Button_vf111 (0x00534330) against the original code. Lab v2: the direct calls 0x004BEAF0 (copy of the ZBUTTON part, __thiscall, 1 stack arg)
// and 0x00533D10 (copy of the +0xB4 part, __thiscall, 1 stack arg) are mocked; the virtual call src->vf115(0x0010042B) (vtable slot 115, RET 4) is a vtable mock.
// * The slot-115 mock returns EAX with AL == 0 but random upper bits (the original tests only AL and leaves the full EAX), 0, or a non-zero AL with random upper bits.
// * The 0x004BEAF0 mock randomly switches the vtable pointer of `src` between two mock tables (slot 115 logs a different id in each): the original reads the vtable
//   AFTER that call, so a version that read it earlier is caught. The same test also runs with src == this (aliasing).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2Button_vf111.cpp"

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
uint32_t __fastcall Mock4BEAF0(void* self, void*, void* src) {
    lab::rec(0x004BEAF0, self, src);
    for (size_t k = 4; k < 0xC4; k += 4) lab::put32(self, k, lab::ret32());     // skip dword 0 (the vtable pointer, in case src == this)
    lab::putp(src, 0, (lab::ret32() & 1) ? g_vtB->slot : g_vtA->slot);          // the vtable of src changes during the call
    return lab::ret32();
}
uint32_t __fastcall Mock533D10(void* self, void*, void* srcPart) {
    lab::rec(0x00533D10, self, srcPart);
    lab::put32(self, 4, lab::ret32());                                         // the +0xB4 sub-object: dwords +4 and +8
    lab::put32(self, 8, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00534330, 56, CHM2Button_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00534330;
    lab::MockVT vtA, vtB;
    vtA.set(115, (void*)&Mock115<115>);
    vtB.set(115, (void*)&Mock115<0x1115>);
    g_vtA = &vtA;
    g_vtB = &vtB;
    lab::CallMocks cm;
    cm.mock(0x004BEAF0, (void*)&Mock4BEAF0);
    cm.mock(0x00533D10, (void*)&Mock533D10);
    cm.sites({0x00534339, 0x0053435E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t selfBuf[0xD0];
    alignas(16) uint8_t srcBuf[0xD0];
    lab::Scene sc;
    sc.add(selfBuf, sizeof selfBuf);
    sc.add(srcBuf, sizeof srcBuf);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, selfBuf, sizeof selfBuf);
        lab::fill(c.rng, srcBuf, sizeof srcBuf);
        void* const self = selfBuf;
        void* const src = ((c.rng.u32() & 7) == 0) ? static_cast<void*>(selfBuf) : static_cast<void*>(srcBuf);
        lab::putp(src, 0, c.rng.coin() ? vtA.slot : vtB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::CHM2Button_vf111(self, nullptr, src); });
    }
    g_vtA = g_vtB = nullptr;
}
