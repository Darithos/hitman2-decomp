// Differential test: ZIKLNKOBJ_vf222 (0x00470FA0) against the original code. Lab v2: the three direct callees are mocked (tests/lab/callmock.h), vtable slots 226 / 227 get mocks.
//   slots 226 / 227     __thiscall (this): return -1 about one time in four (the early exits are full 32-bit compares: near misses are scripted too), else a random EAX
//   0x0046FB50          __thiscall (ECX = this+0x1A0), 3 stack args (a1, a2, 0), RET 0xC; also rewrites the byte this+0x105 (the original re-reads it after the call)
//   0x0046FE30          __thiscall (ECX = this+0x1A0), no args: random EAX whose AL is 0 / non-zero (the original tests AL only)
//   0x0046FBC0          __thiscall (ECX = this+0x1A0), 2 stack args (0.8f, 0), RET 8: random full EAX
// The post-state includes the dword read-modify-write `or [this+0x105],1`. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf222.cpp"

namespace {
uint32_t Minus1ish() {
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: case 1: return 0xFFFFFFFFu;
        case 2: return 0xFFFFFF00u | (r >> 8 & 0xFEu);        // low byte != 0xFF
        case 3: return 0x00FFFFFFu;
        default: return lab::ret32();
    }
}
uint32_t __fastcall M226(void* self, void*) { lab::rec(226, self); return Minus1ish(); }
uint32_t __fastcall M227(void* self, void*) { lab::rec(227, self); return Minus1ish(); }
uint32_t __fastcall M46FB50(void* ecxv, void*, uint32_t x, uint32_t y, uint32_t z) {
    lab::rec(0x0046FB50, ecxv, x, y, z);
    lab::put32(static_cast<uint8_t*>(ecxv) - 0x1A0, 0x105, lab::ret32());     // this + 0x105
    return lab::ret32();
}
uint32_t __fastcall M46FE30(void* ecxv, void*) {
    lab::rec(0x0046FE30, ecxv);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return r & 0xFFFFFF00u;                      // AL == 0
        case 1: return r | 1u;
        case 2: return 0;
        default: return lab::ret32();
    }
}
} // namespace

LAB_TEST(0x00470FA0, 103, ZIKLNKOBJ_vf222) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00470FA0;
    lab::MockVT vt;
    vt.set(226, (void*)&M226);
    vt.set(227, (void*)&M227);
    lab::CallMocks cm;
    cm.mock(0x0046FB50, (void*)&M46FB50);
    cm.mock(0x0046FE30, (void*)&M46FE30);
    cm.mock(0x0046FBC0, (void*)&lab::MockU32<0x0046FBC0, uint32_t, uint32_t>::fn);
    cm.sites({0x00470FD4, 0x00470FE4, 0x00470FF6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZIKLNKOBJ_vf222(self, nullptr, a1, a2); });
    }
}
