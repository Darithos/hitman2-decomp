// Differential test: ZIKLNKOBJ_vf188 (0x00470EB0) against the original code. Lab v2: both direct callees are mocked (tests/lab/callmock.h):
//   0x00613FB0  __thiscall (ECX = this->0x6C), 4 stack args (this, a1, a2, a3), RET 0x10. Result: random full EAX whose AL is zero about half of the time (the original tests AL only;
//               the upper bits of a non-zero-AL result are returned as they are).
//   0x0047BD30  __thiscall (ECX = this, unused by the real code), 3 stack args (a1, a2, a3), RET 0xC. The real callee writes 4 dwords through a1; the mock does the same into a
//               real test block (a1 always points at one) and returns a random full EAX (the real one returns a1).
// The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf188.cpp"

namespace {
uint32_t __fastcall M613FB0(void* ecxv, void*, void* thisv, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00613FB0, ecxv, thisv, a1, a2, a3);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return r & 0xFFFFFF00u;                      // AL == 0 (usually non-zero upper bits)
        case 1: return 0;
        case 2: return r | 1u;                               // AL != 0
        default: return (lab::ret32() & 0xFFFFFF00u) | (r >> 8 & 0xFEu) | 1u;
    }
}
uint32_t __fastcall M47BD30(void* ecxv, void*, uint8_t* out, uint32_t a2, uint32_t a3) {
    lab::rec(0x0047BD30, ecxv, out, a2, a3);
    for (int i = 0; i < 4; ++i) lab::put32(out, 4 * i, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00470EB0, 53, ZIKLNKOBJ_vf188) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00470EB0;
    lab::CallMocks cm;
    cm.mock(0x00613FB0, (void*)&M613FB0);
    cm.mock(0x0047BD30, (void*)&M47BD30);
    cm.sites({0x00470EC8, 0x00470EDA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        void* const a1 = out;                                // the pointer the 0x0047BD30 fallback writes through
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZIKLNKOBJ_vf188(self, nullptr, (uint32_t)(uintptr_t)a1, a2, a3); });
    }
}
