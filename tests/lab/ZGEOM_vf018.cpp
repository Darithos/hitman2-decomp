// Differential test: ZGEOM_vf018 (0x0043BDC0, plain RET): tear-down of the data block P = [this+0x10]: vf2 + vf77, then up to five 0x004029D0 releases (__cdecl, 1 argument; mocked at the sites
// 0x0043BE11 / 0x0043BE24 / 0x0043BE6B / 0x0043BE7B / 0x0043BE88 by a NAKED pass-through that returns its ENTRY EAX unchanged half of the time, like the real routine that ends in `call [vt+0xC]; ret`
// or in a tail jump), the range check against the heap described by [[[0x006A8C64]+0x98]+0x1C47] (UNALIGNED dword e, header word at e-8, mask 0x1FFFFFFF), the vf26 call on the pointer global
// 0x006A8C7C (+0x68), 0x0043E910 (thiscall, mocked, site 0x0043BE65) and the final clear of this+0x10. EAX at the ret = the EAX of the LAST release call, whose entry EAX the original
// derives from the path (engine field e, q, the sub-record pointers, the previous results): the full EAX is compared, so every entry-EAX preload of the five release calls is verified (the mock
// answers its entry EAX in half of the calls and a random value otherwise; the first release call is not always the last one executed).
//   * the vf26 mock sometimes rewrites [R+4] / [P+0x1C]: the original re-reads [esi+0x10], [P+0x1C] and [R2+4] after the call, a cached value shows up in the log / memory;
//   * a heap boundary sweep as in the ZGEOM_vf019 test (v < e, v == e, e+size-1, e+size, e == 0, header with the top bits set), A == 0, Q == 0, R == 0, S == 0, X == 0 each drawn independently;
//   * P == 0 returns EAX = 0 (no calls).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf018.cpp"

namespace {
alignas(16) uint8_t g_P[0x40], g_R[0x20], g_R2[0x20], g_S[0x20];
uint32_t __cdecl HFree(uint32_t eaxIn, uint32_t a1) {
    lab::rec(0x004029D0u, nullptr, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MockFree() {          // __cdecl, 1 stack argument (the caller pops it), EAX preloaded by the caller
    __asm {
        push dword ptr [esp + 4]
        push eax
        call HFree
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M26(void* self, void*, uint32_t x) {
    lab::rec(26u, self, x);
    const uint32_t r = lab::ret32();
    if (r & 2u) lab::put32(g_R, 4, 0);
    if (r & 4u) lab::putp(g_P, 0x1C, g_R2);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0043BDC0, 218, ZGEOM_vf018) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0043BDC0;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&MockFree);
    cm.mock(0x0043E910, (void*)&lab::MockU32<0x0043E910>::fn);
    cm.sites({0x0043BE11, 0x0043BE24, 0x0043BE6B, 0x0043BE7B, 0x0043BE88, 0x0043BE65});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vt7c;
    vtSelf.set(2, (void*)&lab::MockU32<2>::fn);
    vtSelf.set(77, (void*)&lab::MockU32<77>::fn);
    vt7c.set(26, (void*)&M26);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t g7c[0x40];
    alignas(16) uint8_t hp[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_P, sizeof g_P);
    sc.add(g_R, sizeof g_R);
    sc.add(g_R2, sizeof g_R2);
    sc.add(g_S, sizeof g_S);
    sc.add(hp, sizeof hp);
    sys.declare(sc);
    sc.globalPtr(0x006A8C7C, g7c, sizeof g7c);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_P, sizeof g_P);
        lab::fill(c.rng, g_R, sizeof g_R);
        lab::fill(c.rng, g_R2, sizeof g_R2);
        lab::fill(c.rng, g_S, sizeof g_S);
        lab::fill(c.rng, g7c, sizeof g7c);
        lab::fill(c.rng, hp, sizeof hp);
        sys.fill(c.rng);
        lab::putp(g7c, 0, vt7c.slot);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x10, c.rng.below(10) == 0 ? nullptr : (void*)g_P);
        // heap description
        const uint32_t e = (uint32_t)(uintptr_t)(hp + 16);
        const uint32_t size = 4u + c.rng.below(0x40);
        uint32_t hdr = size;
        if (c.rng.below(3) == 0) hdr |= 0xE0000000u;
        lab::put32(hp, 8, hdr);
        uint32_t eng, a;
        switch (c.rng.below(10)) {
        case 0: eng = e; a = e - 1; break;
        case 1: eng = e; a = e; break;
        case 2: eng = e; a = e + size - 1; break;
        case 3: eng = e; a = e + size; break;
        case 4: eng = e; a = e + size + 1; break;
        case 5: eng = e; a = 0; break;
        case 6: eng = 0; a = c.rng.u32() | 1u; break;
        case 7: eng = 0xFFFF0000u; a = 0xFFFE0000u + c.rng.below(0x10000); break;
        case 8: eng = e; a = e + c.rng.below(0x80); break;
        default: eng = e; a = c.rng.u32() | 1u; break;
        }
        lab::put32(sys.engine, 0x1C47, eng);
        lab::put32(g_P, 0x0C, a);
        lab::put32(g_P, 0x10, c.rng.below(3) == 0 ? 0u : (c.rng.u32() | 1u));                     // q
        lab::putp(g_P, 0x1C, c.rng.below(4) == 0 ? nullptr : (void*)g_R);                           // R
        const uint32_t sv = c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)g_S;
        lab::put32(g_R, 4, sv);                                                                      // S == [R+4] == b (the same field)
        lab::put32(g_R2, 4, c.rng.below(2) ? 0u : (uint32_t)(uintptr_t)g_S);
        lab::put32(g_S, 4, c.rng.below(3) == 0 ? 0u : (c.rng.u32() | 1u));                          // X
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGEOM_vf018(self, nullptr); });
    }
}
