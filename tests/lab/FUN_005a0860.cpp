// Differential test: FUN_005a0860 (0x005A0860, __thiscall, one stack argument (a float[3] pointer), RET 4, x87) against the original code.
//   0x0059C1F0 (site 0x005A0868, __thiscall RET 4: the frame object's constructor) logs its argument (this) and remembers its ECX (the frame object q), then fills q's 0x30 bytes with
//   scripted data;
//   0x0059C850 (site 0x005A089E, __thiscall RET 0xC) logs whether its ECX is that q, the offsets of its first two arguments from q (-0x14 and -0xC in the original's frame), the 3 dwords
//   of the vector (x, y + [0x63B874] as float bits, z), the dword its third argument points at (the caller's argument slot: = pos) and q's 0x30 bytes; it stores byte 1 through the
//   third argument like the real callee, fills the 8-byte out buffer, and returns 0 / a value with AL = 0 / random (setne al vs. bits 8..31).
// pos[1] is driven through special float patterns (zeros, denormals, NaNs incl. signalling, infinities). Full EAX, the call log and the post-state of pos are compared.
// Run at FNLAB_PC 24 / 53 / 64.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005a0860.cpp"

namespace {
uintptr_t a086_q = 0;
uint32_t __fastcall a086_Ctor(void* self, void*, uint32_t a) {
    lab::rec(0x0059C1F0u, nullptr, a);
    a086_q = (uintptr_t)self;
    for (int k = 0; k < 0x30; ++k) ((uint8_t*)self)[k] = (uint8_t)lab::ret32();
    return (uint32_t)(uintptr_t)self;
}
uint32_t __fastcall a086_Query(void* self, void*, uint8_t* out, const uint8_t* v, uint8_t* flag) {
    const uintptr_t q = (uintptr_t)self;
    lab::rec(0x0059C850u, nullptr, q == a086_q ? 1u : 0u, (uint32_t)((uintptr_t)out - q), (uint32_t)((uintptr_t)v - q), lab::get32(v, 0), lab::get32(v, 4), lab::get32(v, 8),
             lab::get32(flag, 0));
    for (int k = 0; k < 0x30; k += 4) lab::g_env.log.push_back(lab::get32(self, k));
    *flag = 1;
    for (int k = 0; k < 8; ++k) out[k] = (uint8_t)lab::ret32();
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return 0u;
        case 1: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
} // namespace

LAB_TEST(0x005A0860, 78, FUN_005a0860) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005A0860;
    lab::CallMocks cm;
    cm.mock(0x0059C1F0, (void*)&a086_Ctor);
    cm.mock(0x0059C850, (void*)&a086_Query);
    cm.sites({0x005A0868, 0x005A089E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t pos[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pos, sizeof pos);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pos, sizeof pos);
        lab::put32(pos, 4, c.rng.coin() ? lab::specialF32(c.rng) : lab::specialF32q(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pos); }, [&] { return h2::impl::FUN_005a0860(self, nullptr, pos); });
    }
}
