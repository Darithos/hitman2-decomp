// Differential test: ZWINOBJ_vf132 (0x004BAB50) against the original code. Lab v2 + the g_pSysInterface fixture (sysif.h: [[0x006A8C64]+0x98] = engine block; the GeomPtrToRef call 0x424310 is mocked
// and logs its ECX). Direct call 0x004BA7E0 (6 stack args, RET 0x18) is mocked: it logs this, arg0, a3, the three DISTANCES between its output pointers (the frame addresses differ between
// original and ours; relative distances show the layout) and the bit patterns of C1 (the first x87 block's result); it then writes random dwords over the whole 0x68-byte frame of the
// caller (R2: the frame base is derived from its C1 pointer, frame offset +0x2C) and finally the scripted L2 vector. A quarter of the time it also switches [this+8] to a second box block, so
// the original's re-reads of [this+8] after the call are observable. The original is called through lab::EaxThunk (entry EAX K, ours gets K as entryEax); x87 flags are cleared before each call
// (fnclex) so the sticky exception bits that reach EAX through `fnstsw ax` (IE/DE/PE ... after fadd/fsub of specials) are compared as well. The high half of EAX on the exit paths is a STACK
// address in both (the original's `lea eax,[esp+0x14]`): both lambdas replace a high half that lies in the thread's stack range with a constant before the compare (everything else is
// compared bit for bit). Run at FNLAB_PC=24, 53, 64.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/ui/ZWINOBJ_vf132.cpp"

namespace {
alignas(16) uint8_t g_self[0x40];
alignas(16) uint8_t g_boxA[0x50];
alignas(16) uint8_t g_boxB[0x50];
uint32_t g_L2[3];
uint32_t g_switch = 0;

__declspec(noinline) void clearX87Flags() { __asm { fnclex } }
uint32_t normStack(uint32_t v) {
    const NT_TIB* tib = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    const uint32_t lo = (uint32_t)(uintptr_t)tib->StackLimit >> 16, hi = (uint32_t)(uintptr_t)tib->StackBase >> 16;
    const uint32_t h = v >> 16;
    return (h >= lo - 1 && h <= hi + 1) ? ((v & 0xFFFFu) | 0x5A5A0000u) : v;
}

uint32_t __fastcall M_Hit(void* self, void*, uint32_t arg0, uint32_t a3, uint32_t pC1, uint32_t pL2, uint32_t pL3, uint32_t pL4) {      // 0x004BA7E0
    lab::rec(0x004BA7E0u, self, arg0, a3, pL2 - pC1, pL3 - pC1, pL4 - pC1);
    const uint32_t* c1 = (const uint32_t*)(uintptr_t)pC1;
    lab::rec(0x004BA7E1u, nullptr, c1[0], c1[1], c1[2]);
    uint8_t* base = (uint8_t*)(uintptr_t)pC1 - 0x2C;
    for (int i = 0; i < 0x68; i += 4) lab::put32(base, i, lab::ret32());
    lab::put32((void*)(uintptr_t)pL2, 0, g_L2[0]);
    lab::put32((void*)(uintptr_t)pL2, 4, g_L2[1]);
    lab::put32((void*)(uintptr_t)pL2, 8, g_L2[2]);
    if (g_switch) lab::putp(g_self, 8, g_boxB);
    return lab::ret32();
}
uint32_t pickSmall(lab::Rng& r) {
    if (r.below(10) == 0) return lab::specialF32(r);
    float f = r.f(-0.4f, 0.4f); uint32_t u; memcpy(&u, &f, 4); return u;
}
uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
float bitsf(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
}

LAB_TEST(0x004BAB50, 461, ZWINOBJ_vf132) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, const float*, uint32_t);
    lab::EaxThunk th(0x004BAB50);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004BA7E0, (void*)&M_Hit);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x004BABC3, 0x004BACF9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t a1[0x20];
    alignas(16) float a2[4];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_boxA, sizeof g_boxA);
    sc.add(g_boxB, sizeof g_boxB);
    sc.add(a1, sizeof a1);
    sc.add(a2, sizeof a2);
    sys.declare(sc);
    for (int i = 0; i < 30000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_boxA, sizeof g_boxA);
        lab::fill(c.rng, g_boxB, sizeof g_boxB);
        lab::fill(c.rng, a1, sizeof a1);
        lab::fill(c.rng, a2, sizeof a2);
        sys.fill(c.rng);
        lab::putp(g_self, 8, g_boxA);
        if (c.rng.below(8) == 0) lab::put32(g_self, 0x24, 0x80u);
        else if (lab::get32(g_self, 0x24) == 0x80u) lab::put32(g_self, 0x24, 0x81u);
        for (int k = 0; k < 3; ++k) { a2[k] = c.rng.f(-2.0f, 2.0f); }
        for (int k = 0x24; k < 0x4C; k += 4) lab::put32(g_boxA, k, pickSmall(c.rng));
        for (int k = 0x24; k < 0x4C; k += 4) lab::put32(g_boxB, k, pickSmall(c.rng));
        for (int k = 0; k < 3; ++k) g_L2[k] = pickSmall(c.rng);
        for (int ax = 0; ax < 2; ++ax) {                                      // x, y box checks
            const uint32_t kind = c.rng.below(10);
            const uint32_t o30 = 0x30 + 4 * ax, o40 = 0x40 + 4 * ax;
            const float o40v = c.rng.f(0.5f, 2.0f);
            switch (kind) {
                case 0: case 1: case 2: case 3: case 4:
                    lab::putF(g_boxA, o40, o40v); lab::putF(g_boxA, o30, c.rng.f(-0.2f, 0.2f)); g_L2[ax] = fbits(c.rng.f(-0.3f, 0.3f)); break;
                case 5: lab::putF(g_boxA, o40, o40v); lab::putF(g_boxA, o30, 0.0f); g_L2[ax] = fbits(o40v); break;                    // M == 0
                case 6: lab::putF(g_boxA, o40, o40v); lab::putF(g_boxA, o30, 0.0f); g_L2[ax] = fbits(-o40v); break;                   // N == 0
                case 7: lab::putF(g_boxA, o40, 0.1f); lab::putF(g_boxA, o30, 0.0f); g_L2[ax] = fbits(1.0f); break;                    // M > 0
                case 8: lab::putF(g_boxA, o40, 0.1f); lab::putF(g_boxA, o30, 0.0f); g_L2[ax] = fbits(-1.0f); break;                   // N < 0
                default: break;                                                                                                       // random small / special
            }
        }
        { const uint32_t zk = c.rng.below(5); const float z = bitsf(g_L2[2]);                                                          // L2.z against a1->0xC
          if (zk == 0) { lab::putF(a1, 0xC, z + 1.0f); } else if (zk == 1) { lab::put32(a1, 0xC, g_L2[2]); } else if (zk == 2) { lab::putF(a1, 0xC, z - 1.0f); }
          else if (zk == 3) { lab::put32(a1, 0xC, lab::specialF32(c.rng)); } }
        if (c.rng.below(4) != 0) { lab::putF(a1, 0xC, bitsf(g_L2[2]) + 0.5f); }
        g_switch = c.rng.below(4) == 0;
        const uint32_t a3 = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); return normStack(original(g_self, a1, a2, a3)); },
                  [&] { clearX87Flags(); return normStack(h2::impl::ZWINOBJ_vf132(g_self, k, a1, a2, a3)); });
    }
}
