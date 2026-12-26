// Differential test: ZIKLNKOBJ_vf235 (0x00471240) against the original code. Lab v2: all six call sites are mocked (tests/lab/callmock.h).
//   0x0046FE30  __thiscall, no stack args: AL half decides (0 half of the time, else a non-zero byte), bits 8..31 junk. Naked wrapper that keeps ECX: the original does NOT reload
//               ECX between this call and the 0x0046FDD0 call (the real callee leaves ECX alone)
//   0x0046FDD0  __thiscall, no stack args: returns g_v (equal to the a1 argument a third of the time). Naked wrapper keeping ECX and EDX (the original keeps a1 in EDX across it)
//   0x0046FB50  (0, 0, a1) RET 12;  0x0046FC90 (a3..a6) RET 16;  0x0046FBC0 (a2, 0) RET 8:  random full EAX. 0x0046FC90 and 0x0046FBC0 also change the dword at this+0x105 (the sub-object
//               is at this+0x153, so ECX-0x4E): the original RE-READS it afterwards (`test [edi+0x105],0x200000`, `or [edi+0x105],0x200000`), so a cached copy shows up in the post-state
// The caller's EAX on entry is a random K supplied through lab::EaxThunk and the FULL EAX is compared (byte [this+0x136] != 0 path = (K & 0xFFFFFF00) | byte).
#include "lab.h"
#include "entry_eax.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf235.cpp"

namespace {
uint32_t g_v = 0;                                                              // what 0x0046FDD0 returns in this iteration

uint32_t __cdecl H46FE30(void* self) {
    lab::rec(0x0046FE30, self);
    const uint32_t r = lab::ret32();
    const uint32_t k = lab::ret32();
    const uint32_t al = (k & 1) ? 0u : (1u + (k >> 8) % 255u);
    return (r & 0xFFFFFF00u) | al;
}
__declspec(naked) uint32_t M46FE30() {
    __asm {
        push ecx            // saved copy
        push ecx            // argument of the handler
        call H46FE30
        add  esp, 4
        pop  ecx
        ret
    }
}
uint32_t __cdecl H46FDD0(void* self) {
    lab::rec(0x0046FDD0, self);
    return g_v;
}
__declspec(naked) uint32_t M46FDD0() {
    __asm {
        push edx
        push ecx            // saved copy
        push ecx            // argument of the handler
        call H46FDD0
        add  esp, 4
        pop  ecx
        pop  edx
        ret
    }
}
void touchFlags(void* sub, uint32_t mask) { uint8_t* p = static_cast<uint8_t*>(sub) - 0x4E; lab::put32(p, 0, lab::get32(p, 0) ^ mask); }
uint32_t __fastcall M46FC90(void* sub, void*, uint32_t a, uint32_t b, uint32_t c2, uint32_t d) {
    lab::rec(0x0046FC90, sub, a, b, c2, d);
    const uint32_t k = lab::ret32();
    touchFlags(sub, (k & 1) ? 0x200000u : 0u);
    return lab::ret32();
}
uint32_t __fastcall M46FBC0(void* sub, void*, uint32_t a, uint32_t b) {
    lab::rec(0x0046FBC0, sub, a, b);
    touchFlags(sub, lab::ret32() & lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00471240, 151, ZIKLNKOBJ_vf235) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x00471240);
    const Fn original = th.as<Fn>();
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x0046FE30, (void*)&M46FE30);
    cm.mock(0x0046FDD0, (void*)&M46FDD0);
    cm.mock(0x0046FB50, (void*)&lab::MockU32<0x0046FB50, U, U, U>::fn);
    cm.mock(0x0046FC90, (void*)&M46FC90);
    cm.mock(0x0046FBC0, (void*)&M46FBC0);
    cm.sites({0x0047125A, 0x00471267, 0x00471277, 0x0047129E, 0x004712B1, 0x004712C3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) != 0) self[0x136] = 0;                              // byte set a quarter of the time -> early exit
        g_v = c.rng.u32();
        const uint32_t a1 = (c.rng.below(3) == 0) ? g_v : c.rng.u32();
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32();
        const uint32_t k = c.rng.u32();                                         // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5, a6); },
                  [&] { return h2::impl::ZIKLNKOBJ_vf235(self, k, a1, a2, a3, a4, a5, a6); });
    }
}
