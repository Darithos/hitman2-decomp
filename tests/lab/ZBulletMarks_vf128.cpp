// Differential test: ZBulletMarks_vf128 (0x0044D5F0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface) via tests/lab/sysif.h: sys.blk+0x18A0 points at the scene object A
// (vtable slot 31) whose +0x18 points at the object B (vtable slots 14 and 47); sys.blk+0x98 is the engine block. Second candidates A2 / B2 / sys2 exist and the mocks swap them in between the
// calls (decided by the scripted random stream, identical for both sides) so every re-read of the original (the global, +0x18A0, +0x18, [this+8], [this+0x54], [this+0x20]) is checked in position.
//   vf14 (slot 14, 2 stack args)  naked mock: logs (this, a1, a2); null about 1/16, else entry EAX unchanged / only AL written / all of EAX (random). Sometimes raises [this+0x20] (never below i+1).
//   vf47 (slot 47, 2 stack args)  naked mock: logs (this, a1, a2); null / entry EAX unchanged (= the g_pSysInterface value) / a valid pointer to a descriptor block.
//   vf31 (slot 31, 1 stack arg)   naked mock: logs (this, a1); null / entry EAX unchanged (= the vf47 result) / a valid pointer to a record block (byte +2 is the next argument).
//   0x00422C70 GetMaterialDesc    __thiscall(ecx, 1 stack arg) RET 4: logs (this, a1); null / one of two material blocks.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZBulletMarks_vf128.cpp"

namespace {
uint8_t *g_self, *g_objN[2], *g_arr[2], *g_A[2], *g_B[2], *g_D[2], *g_M[2], *g_sys, *g_sys2;

void perturb() {
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::putp(g_sys, 0x18A0, g_A[(r >> 3) & 1]);
    if (((r >> 4) & 7) == 0) lab::putp(g_A[0], 0x18, g_B[(r >> 7) & 1]);
    if (((r >> 8) & 7) == 0) lab::putp(g_A[1], 0x18, g_B[(r >> 11) & 1]);
    if (((r >> 12) & 7) == 0) h2::gset<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)(((r >> 15) & 1) ? g_sys2 : g_sys));
    if (((r >> 16) & 7) == 0) lab::putp(g_self, 0x8, g_objN[(r >> 19) & 1]);
    if (((r >> 20) & 7) == 0) lab::putp(g_self, 0x54, g_arr[(r >> 23) & 1]);
}
uint32_t P(const void* p) { return (uint32_t)(uintptr_t)p; }

uint32_t __cdecl H14(void* ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(14, ecxv, a1, a2);
    perturb();
    const uint32_t r2 = lab::ret32();
    if ((r2 & 7) == 0 && a2 < 6) lab::put32(g_self, 0x20, a2 + 1 + (r2 >> 4) % 3);
    const uint32_t r = lab::ret32();
    switch (r & 15) {
        case 0: return 0u;
        case 1: case 2: case 3: case 4: return eaxIn;                                   // returns without writing EAX
        case 5: case 6: case 7: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);  // mov al, x
        default: return lab::ret32() | 1u;
    }
}
uint32_t __cdecl H47(void* ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(47, ecxv, a1, a2);
    perturb();
    const uint32_t r = lab::ret32();
    switch (r % 6) {
        case 0: return 0u;
        case 1: case 2: return eaxIn;                                                   // the g_pSysInterface value: a valid pointer
        case 3: return P(g_D[0]);
        default: return P(g_D[1]);
    }
}
uint32_t __cdecl H31(void* ecxv, uint32_t eaxIn, uint32_t a1) {
    lab::rec(31, ecxv, a1);
    perturb();
    const uint32_t r = lab::ret32();
    switch (r % 6) {
        case 0: return 0u;
        case 1: case 2: return eaxIn;                                                   // the vf47 result: a valid pointer
        case 3: return P(g_D[0]);
        default: return P(g_D[1]);
    }
}
__declspec(naked) void M14() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H14
        add  esp, 16
        ret  8
    }
}
__declspec(naked) void M47() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H47
        add  esp, 16
        ret  8
    }
}
__declspec(naked) void M31() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H31
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall M422C70(void* self, void*, uint32_t a) {
    lab::rec(0x00422C70, self, a);
    perturb();
    const uint32_t r = lab::ret32();
    switch (r % 5) {
        case 0: return 0u;
        case 1: case 2: return P(g_M[0]);
        default: return P(g_M[1]);
    }
}
} // namespace

LAB_TEST(0x0044D5F0, 157, ZBulletMarks_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044D5F0;
    lab::CallMocks cm;
    cm.mock(0x00422C70, (void*)&M422C70);
    cm.sites({0x0044D66B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(31, (void*)&M31);
    vtB.set(14, (void*)&M14);
    vtB.set(47, (void*)&M47);
    alignas(16) uint8_t self[0x80], objN[2][0x100], arr[2][0x80], A[2][0x100], B[2][0x100], D[2][0x40], M[2][0x80], eng2[0x40], sys2[0x2000];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sys2, sizeof sys2);
    sc.add(eng2, sizeof eng2);
    for (int k = 0; k < 2; ++k) {
        sc.add(objN[k], sizeof objN[k]); sc.add(arr[k], sizeof arr[k]); sc.add(A[k], sizeof A[k]);
        sc.add(B[k], sizeof B[k]); sc.add(D[k], sizeof D[k]); sc.add(M[k], sizeof M[k]);
        g_objN[k] = objN[k]; g_arr[k] = arr[k]; g_A[k] = A[k]; g_B[k] = B[k]; g_D[k] = D[k]; g_M[k] = M[k];
    }
    sys.declare(sc);
    g_self = self; g_sys = sys.blk; g_sys2 = sys2;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sys2, sizeof sys2);
        lab::fill(c.rng, eng2, sizeof eng2);
        sys.fill(c.rng);
        for (int k = 0; k < 2; ++k) {
            lab::fill(c.rng, objN[k], sizeof objN[k]); lab::fill(c.rng, arr[k], sizeof arr[k]); lab::fill(c.rng, A[k], sizeof A[k]);
            lab::fill(c.rng, B[k], sizeof B[k]); lab::fill(c.rng, D[k], sizeof D[k]); lab::fill(c.rng, M[k], sizeof M[k]);
            lab::putp(A[k], 0, vtA.slot);
            lab::putp(A[k], 0x18, B[k]);
            lab::putp(B[k], 0, vtB.slot);
        }
        lab::putp(sys.blk, 0x18A0, A[0]);
        lab::putp(sys2, 0x18A0, A[1]);
        lab::putp(sys2, 0x98, eng2);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                                  // the mocks re-point the global: start every case from g_pSysInterface = sys.blk
        lab::putp(self, 0x8, objN[c.rng.below(2)]);
        lab::putp(self, 0x54, arr[c.rng.below(2)]);
        lab::put32(self, 0x20, c.rng.below(6) == 0 ? 0u : 1u + c.rng.below(4));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBulletMarks_vf128(self, nullptr); });
    }
}
