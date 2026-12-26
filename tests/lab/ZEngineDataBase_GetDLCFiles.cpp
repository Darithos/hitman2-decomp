// Differential test: ZEngineDataBase_GetDLCFiles (0x0041E360) against the original code (x87: run it at FNLAB_PC=24, 53 and 64 as well).
//   * a1 == null: the list walk (0x005AFBB0 ctor, 0x005AE270 begin, 0x005AE2D0 next (writes the iterator X: 0 ends the loop), 0x0041E350 AddDlc, 0x005AFC30 dtor).
//   * a1 != null: a chunk file built per case: sign bit set in a1[1], list start a1+0x10 or a1+a1[4]*4+0x14, 0..2 filler chunks before the 'DLCF' chunk, all four chunk flag kinds
//     (0 / 0x40000000 / 0x80000000 / 0xC0000000), count 0..4, random NUL-rich strings. The FILD/FDIV/FSTP float goes to 0x00422CF0 (MockF32: its ST0 result is popped by the caller).
//   * 0x00619070 (cdecl) scripted 0 / non-zero, 0x00422B70 is a NAKED pass-through that returns its ENTRY EAX half of the time (the original's EAX at the call: ~L's result, or the count),
//     compared in full.
//   * Stack objects L and X are logged as small ids (their addresses differ between the original's and our frame); the x87 stack depth is appended to the call log.
//   * NOT driven: the paths into 0x0041E438 (null dereference [4]) -> instructions 0x0041E438 and 0x0041E41A stay unexecuted (see the source header).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_GetDLCFiles.cpp"

namespace {
uintptr_t g_ids[8];
int g_nid = 0;
uint32_t norm(const void* p) {
    uint32_t spv;
    __asm { mov spv, esp }
    const uintptr_t d = (uintptr_t)p - spv;
    if (d >= 0x4000) return (uint32_t)(uintptr_t)p;
    for (int k = 0; k < g_nid; ++k) if (g_ids[k] == (uintptr_t)p) return 0x57AC0000u + k;
    if (g_nid < 8) g_ids[g_nid++] = (uintptr_t)p;
    return 0x57AC0000u + (g_nid - 1);
}
uint32_t fpuTop() {
    unsigned short sw = 0;
    __asm { fnstsw sw }
    return (sw >> 11) & 7;
}
uint32_t __fastcall M5AFBB0(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x5AFBB0u, nullptr, norm(self), a, b); return lab::ret32(); }
uint32_t __fastcall M5AE270(void* self, void*, uint8_t* x) {
    lab::rec(0x5AE270u, nullptr, norm(self), norm(x));
    for (int k = 0; k < 3; ++k) lab::put32(x, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5AE2D0(void* self, void*, uint8_t* x) {
    lab::rec(0x5AE2D0u, nullptr, norm(self), norm(x), lab::get32(x, 0), lab::get32(x, 4), lab::get32(x, 8));
    const uint32_t r = lab::ret32();
    lab::put32(x, 0, (r % 4 == 0) ? 0u : (r | 1u));
    lab::put32(x, 4, lab::ret32());
    lab::put32(x, 8, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5AFC30(void* self, void*) { lab::rec(0x5AFC30u, nullptr, norm(self)); return lab::ret32(); }
uint32_t __cdecl M619070(uint32_t a, uint32_t b) { lab::rec(0x619070u, nullptr, a, b); const uint32_t r = lab::ret32(); return (r & 1) ? (r | 2) : 0u; }
uint32_t __cdecl H422B70(void* self, uint32_t eaxIn) {
    lab::rec(0x422B70u, self, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M422B70() {            // thiscall, no stack args, EAX at entry is passed on
    __asm {
        push eax
        push ecx
        call H422B70
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0041E360, 541, ZEngineDataBase_GetDLCFiles) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0041E360;
    lab::CallMocks cm;
    cm.mock(0x005AFBB0, (void*)&M5AFBB0);
    cm.mock(0x005AE270, (void*)&M5AE270);
    cm.mock(0x005AE2D0, (void*)&M5AE2D0);
    cm.mock(0x0041E350, (void*)&lab::MockU32<0x0041E350, uint32_t>::fn);
    cm.mock(0x005AFC30, (void*)&M5AFC30);
    cm.mock(0x00422CF0, (void*)&lab::MockF32<0x00422CF0, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00619070, (void*)&M619070);
    cm.mock(0x00422B70, (void*)&M422B70);
    cm.sites({0x0041E393, 0x0041E3A5, 0x0041E3B3, 0x0041E3C3, 0x0041E3D1, 0x0041E3E8, 0x0041E4E8, 0x0041E506, 0x0041E526, 0x0041E537, 0x0041E563});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x40];
    alignas(16) static uint8_t cf[0x800];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cf, sizeof cf);
    static const uint8_t alpha[] = {'a', 'b', 'c', '.', 'x', 0, 0, 'd'};
    static const uint32_t kinds[] = {0u, 0x40000000u, 0x80000000u, 0xC0000000u};
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (size_t j = 0; j < sizeof cf; ++j) cf[j] = alpha[c.rng.below(sizeof alpha)];
        memset(cf + sizeof cf - 32, 0, 32);
        void* a1 = cf;
        if (c.rng.below(5) == 0) a1 = nullptr;
        else {
            const bool big = c.rng.below(2) == 0;
            const uint32_t kdw = c.rng.below(4);
            uint32_t p = big ? 0x14u + 4u * kdw : 0x10u;
            const uint32_t m = c.rng.below(3);
            lab::put32(cf, 4, 0x80000000u | (big ? 0x40000000u : 0u) | (c.rng.u32() & 0x3FFFFFFFu));
            lab::put32(cf, 0x10, kdw);
            lab::put32(cf, 0xC, m + 1 + c.rng.below(3));
            for (uint32_t k = 0; k < m; ++k) {
                const uint32_t S = 0x10 + 4 * c.rng.below(12);
                lab::put32(cf, p, 0x12345678u + c.rng.below(1000));
                lab::put32(cf, p + 4, S | (c.rng.u32() & 0xC0000000u));
                p += S;
            }
            const uint32_t kf = kinds[c.rng.below(4)];
            const uint32_t L = (c.rng.below(8) == 0) ? 0u : 4u + c.rng.below(0x60);
            const uint32_t off = 0x14;
            lab::put32(cf, p, 0x46434C44u);
            const bool flagged = kf != 0;
            lab::put32(cf, p + 4, kf | (flagged ? off + L : 8 + L));
            if (flagged) lab::put32(cf, p + 8, off);
            if (kf == 0x40000000u) lab::put32(cf, p + 0xC, 1 + c.rng.below(4));
            if (kf == 0xC0000000u) lab::put32(cf, p + 0x10, 1 + c.rng.below(4));
        }
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed,
                  [&] { g_nid = 0; const uint32_t r = original(self, a1); lab::rec(0xF0F0u, nullptr, fpuTop()); return r; },
                  [&] { g_nid = 0; const uint32_t r = h2::impl::ZEngineDataBase_GetDLCFiles(self, nullptr, a1); lab::rec(0xF0F0u, nullptr, fpuTop()); return r; });
    }
}
