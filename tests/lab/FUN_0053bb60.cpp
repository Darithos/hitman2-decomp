// Differential test: FUN_0053bb60 (0x0053BB60, __thiscall, RET 4) against the original code. Globals: g_pSysInterface (lab::SysIf; sys slot 26
// (+0x68) returns T; T slot 21 (+0x54, two arguments) MockZ) and the 16-byte .data string at 0x006A537C (declared, randomised, then made equal to s,
// or equal up to a byte at an odd / even position, so every branch of the inlined compare runs). s is null, empty, or 1..9 capitals in a test block.
// A = this[0x150] (null an eighth of the time) and B = this[0x154]: slot 48 (+0xC0, one argument), slot 149 (+0x254, one argument), slot 151 (+0x25C,
// none); this slot 33 (+0x84) returns V, V[0x68] = W (slot 141 +0x234, none); R = this[0x126]: slot 142 (+0x238) is a naked mock that returns its entry
// EAX (R's vtable) half of the time (checks the preload thunk), slot 141 logged (dead in the original). 0x005636B0 (thiscall RET 4, sites 0x0053BC20,
// 0x0053BC77, 0x0053BCC9, 0x0053BD11) logs ECX and its argument. Byte this[0xD6A] random (bit 6 both ways). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0053bb60.cpp"

namespace {
uint8_t *g_fbT = nullptr, *g_fbV = nullptr;
uint32_t __fastcall fb_Sys26(void* self, void*) { lab::rec(26, self); return (uint32_t)(uintptr_t)g_fbT; }
uint32_t __fastcall fb_S33(void* self, void*) { lab::rec(33, self); return (uint32_t)(uintptr_t)g_fbV; }
void __cdecl fb_Rec142(void* self, uint32_t eax) { lab::rec(142, self, eax); }
uint32_t __cdecl fb_Choose(uint32_t eax) { const uint32_t r = lab::ret32(); return (r & 1) ? eax : r; }
__declspec(naked) uint32_t fb_S142() {
    __asm {
        push eax
        push ecx
        push eax
        push ecx
        call fb_Rec142
        add  esp, 8
        pop  ecx
        pop  eax
        push eax
        call fb_Choose
        add  esp, 4
        ret
    }
}
} // namespace

LAB_TEST(0x0053BB60, 444, FUN_0053bb60) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x0053BB60;
    lab::CallMocks cm;
    cm.mock(0x005636B0, (void*)&lab::MockU32<0x005636B0, uint32_t>::fn);
    cm.sites({0x0053BC20, 0x0053BC77, 0x0053BCC9, 0x0053BD11});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtT, vtA, vtB, vtS, vtW, vtR;
    vtT.set(21, (void*)&lab::MockZ<21, uint32_t, uint32_t>::fn);
    vtA.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    vtA.set(149, (void*)&lab::MockU32<149, uint32_t>::fn);
    vtA.set(151, (void*)&lab::MockU32<151>::fn);
    vtB.set(48, (void*)&lab::MockU32<1048, uint32_t>::fn);
    vtB.set(149, (void*)&lab::MockU32<1149, uint32_t>::fn);
    vtB.set(151, (void*)&lab::MockU32<1151>::fn);
    vtS.set(33, (void*)&fb_S33);
    vtW.set(141, (void*)&lab::MockU32<141>::fn);
    vtR.set(142, (void*)&fb_S142);
    vtR.set(141, (void*)&lab::MockU32<1141>::fn);
    alignas(16) uint8_t self[0xE00];
    alignas(16) uint8_t T[0x10], A[0xA0], B[0x10], V[0x70], W[0x10], R[0x10], Q[0x10];
    alignas(16) char s[0x10];
    g_fbT = T; g_fbV = V;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(T, sizeof T);
    sc.add(A, sizeof A);
    sc.add(B, sizeof B);
    sc.add(V, sizeof V);
    sc.add(W, sizeof W);
    sc.add(R, sizeof R);
    sc.add(Q, sizeof Q);
    sc.add(s, sizeof s);
    sys.declare(sc);
    sys.vt.set(26, (void*)&fb_Sys26);
    sc.global(0x006A537C, 16);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, T, sizeof T);
        lab::fill(c.rng, A, sizeof A);
        lab::fill(c.rng, B, sizeof B);
        lab::fill(c.rng, V, sizeof V);
        lab::fill(c.rng, W, sizeof W);
        lab::fill(c.rng, R, sizeof R);
        lab::fill(c.rng, Q, sizeof Q);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(self, 0, vtS.slot);
        lab::putp(T, 0, vtT.slot);
        lab::putp(A, 0, vtA.slot);
        lab::putp(B, 0, vtB.slot);
        lab::putp(V, 0x68, W);
        lab::putp(W, 0, vtW.slot);
        lab::putp(R, 0, vtR.slot);
        const uint32_t r = c.rng.u32();
        if ((r & 7) == 0) lab::put32(self, 0x150, 0); else lab::putp(self, 0x150, A);
        lab::putp(self, 0x154, B);
        lab::putp(self, 0x126, R);
        lab::putp(self, 0xC28, Q);
        const uint32_t n = 1 + c.rng.u32() % 9;
        for (uint32_t j = 0; j < sizeof s; ++j) s[j] = j < n ? (char)('A' + c.rng.u32() % 3) : 0;
        if ((r >> 3) % 5 == 0) s[0] = 0;
        const uint32_t m = (r >> 6) % 4;
        if (m != 0) {
            for (uint32_t j = 0; j < 16; ++j) sc.setG<uint8_t>(0x006A537C + j, (uint8_t)s[j]);
            if (m == 2) sc.setG<uint8_t>(0x006A537C + (c.rng.u32() % 12), (uint8_t)('a' + c.rng.u32() % 3));
        }
        const char* arg = ((r >> 9) % 5 == 0) ? nullptr : s;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_0053bb60(self, nullptr, arg); });
    }
}
