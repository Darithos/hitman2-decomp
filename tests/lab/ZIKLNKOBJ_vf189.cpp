// Differential test: ZIKLNKOBJ_vf189 (0x00470EF0) against the original code. Lab v2: both direct callees are mocked (tests/lab/callmock.h):
//   0x00613B70  __thiscall (ECX = this->0x6C), 3 stack args (this, a1, a2), RET 0xC. Result: random full EAX whose AL is zero about half of the time (the original tests AL only).
//   0x0047BD50  __thiscall (ECX = this), 2 stack args (a1, a2) = two output buffers, RET 8. The real callee copies 3 dwords into each; the mock writes scripted dwords into real test
//               blocks (a1, a2 always point at them) and returns a random full EAX.
// The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf189.cpp"

namespace {
uint32_t __fastcall M613B70(void* ecxv, void*, void* thisv, uint32_t a1, uint32_t a2) {
    lab::rec(0x00613B70, ecxv, thisv, a1, a2);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return r & 0xFFFFFF00u;                      // AL == 0 (usually non-zero upper bits)
        case 1: return 0;
        case 2: return r | 1u;                               // AL != 0
        default: return (lab::ret32() & 0xFFFFFF00u) | (r >> 8 & 0xFEu) | 1u;
    }
}
uint32_t __fastcall M47BD50(void* ecxv, void*, uint8_t* o1, uint8_t* o2) {
    lab::rec(0x0047BD50, ecxv, o1, o2);
    for (int i = 0; i < 3; ++i) { lab::put32(o1, 4 * i, lab::ret32()); lab::put32(o2, 4 * i, lab::ret32()); }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00470EF0, 43, ZIKLNKOBJ_vf189) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00470EF0;
    lab::CallMocks cm;
    cm.mock(0x00613B70, (void*)&M613B70);
    cm.mock(0x0047BD50, (void*)&M47BD50);
    cm.sites({0x00470F03, 0x00470F10});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t out1[0x20], out2[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out1, sizeof out1);
    sc.add(out2, sizeof out2);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out1, sizeof out1);
        lab::fill(c.rng, out2, sizeof out2);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out1, out2); },
                  [&] { return h2::impl::ZIKLNKOBJ_vf189(self, nullptr, (uint32_t)(uintptr_t)out1, (uint32_t)(uintptr_t)out2); });
    }
}
