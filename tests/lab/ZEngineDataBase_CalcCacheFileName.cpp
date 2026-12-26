// Differential test: ZEngineDataBase_CalcCacheFileName (0x0041D0F0) against the original code.
//   * All callees are mocked (tests/lab/callmock.h): the MYSTR methods 0x005B2A60 / 0x005B2980 / 0x005B2C70 (thiscall, 1 arg), 0x005B28D0 (thiscall, no args), 0x005B3060 (c_str: returns a
//     pointer to one of three 0x80-byte test strings, some empty), 0x005A0E90 / 0x005A0ED0 (cdecl, 2 args: return null or a pointer into a test string; 0x005A0E90 never null for '.' because the
//     original writes through it), 0x005B2150 (ECX/EDX, scripted 0 / non-zero).
//   * The stack MYSTR objects S1/T1/T2 are logged as small ids by first sight (their addresses differ between the original's and our frame); everything else is logged by pointer.
//   * Post-state: the three strings (the original writes a 0 byte and a 3-byte extension into them), the out block, `self`, the extension.
//   * EAX = a1 on every path.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_CalcCacheFileName.cpp"

namespace {
uint8_t g_str[3][0x80];
uintptr_t g_ids[16];
int g_nid = 0;
uint32_t norm(const void* p) {
    uint32_t spv;
    __asm { mov spv, esp }
    const uintptr_t d = (uintptr_t)p - spv;
    if (d >= 0x4000) return (uint32_t)(uintptr_t)p;
    for (int k = 0; k < g_nid; ++k) if (g_ids[k] == (uintptr_t)p) return 0x57AC0000u + k;
    if (g_nid < 16) g_ids[g_nid++] = (uintptr_t)p;
    return 0x57AC0000u + (g_nid - 1);
}
uint32_t __fastcall M2A60(void* self, void*, uint32_t a) { lab::rec(0x5B2A60u, nullptr, norm(self), norm((void*)(uintptr_t)a)); return lab::ret32(); }
uint32_t __fastcall M2980(void* self, void*, uint32_t a) { lab::rec(0x5B2980u, nullptr, norm(self), norm((void*)(uintptr_t)a)); return lab::ret32(); }
uint32_t __fastcall M2C70(void* self, void*, uint32_t a) { lab::rec(0x5B2C70u, nullptr, norm(self), norm((void*)(uintptr_t)a)); return lab::ret32(); }
uint32_t __fastcall M28D0(void* self, void*) { lab::rec(0x5B28D0u, nullptr, norm(self)); return lab::ret32(); }
uint32_t __fastcall M3060(void* self, void*) { lab::rec(0x5B3060u, nullptr, norm(self)); return (uint32_t)(uintptr_t)g_str[lab::ret32() % 3]; }
uint32_t __fastcall M2150(uint32_t ecx, uint32_t edx) { lab::rec(0x5B2150u, nullptr, ecx, edx); const uint32_t r = lab::ret32(); return (r & 1) ? (r | 2) : 0u; }
uint32_t PickPtr() { return (uint32_t)(uintptr_t)(g_str[lab::ret32() % 3] + (lab::ret32() % 0x60)); }
uint32_t __cdecl M0E90(uint32_t s, uint32_t ch) {
    lab::rec(0x5A0E90u, nullptr, s, ch);
    const uint32_t r = lab::ret32();
    if (ch != 0x2E && (r & 3) == 0) return 0;
    return PickPtr();
}
uint32_t __cdecl M0ED0(uint32_t s, uint32_t ch) {
    lab::rec(0x5A0ED0u, nullptr, s, ch);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0u : PickPtr();
}
} // namespace

LAB_TEST(0x0041D0F0, 573, ZEngineDataBase_CalcCacheFileName) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, const void*);
    const Fn original = (Fn)0x0041D0F0;
    lab::CallMocks cm;
    cm.mock(0x005B2A60, (void*)&M2A60);
    cm.mock(0x005B3060, (void*)&M3060);
    cm.mock(0x005A0E90, (void*)&M0E90);
    cm.mock(0x005A0ED0, (void*)&M0ED0);
    cm.mock(0x005B2980, (void*)&M2980);
    cm.mock(0x005B2C70, (void*)&M2C70);
    cm.mock(0x005B28D0, (void*)&M28D0);
    cm.mock(0x005B2150, (void*)&M2150);
    cm.sites({0x0041D120, 0x0041D137, 0x0041D13D, 0x0041D14F, 0x0041D15B, 0x0041D172, 0x0041D18A, 0x0041D1A3, 0x0041D1B7, 0x0041D1C0, 0x0041D1CC, 0x0041D1DD, 0x0041D1E9, 0x0041D200,
              0x0041D214, 0x0041D21A, 0x0041D236, 0x0041D24B, 0x0041D267, 0x0041D280, 0x0041D294, 0x0041D2A5, 0x0041D2B9, 0x0041D2CF, 0x0041D2D5, 0x0041D2F8, 0x0041D30D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0xC80];
    alignas(16) static uint8_t out[0x40];
    alignas(16) static uint8_t ext[8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    sc.add(ext, sizeof ext);
    for (int k = 0; k < 3; ++k) sc.add(g_str[k], sizeof g_str[k]);
    static const uint8_t alpha[] = {'a', 'b', '\\', '.', '/', 'z', '\\', '.'};
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        lab::fill(c.rng, ext, sizeof ext);
        for (int k = 0; k < 3; ++k) {
            for (int j = 0; j < 0x80; ++j) g_str[k][j] = alpha[c.rng.below(sizeof alpha)];
            g_str[k][0x7F] = 0;
            if (c.rng.below(4) == 0) g_str[k][0] = 0;
            else if (c.rng.below(3) == 0) g_str[k][c.rng.below(0x70)] = 0;
        }
        const void* const a2 = c.rng.below(4) == 0 ? nullptr : (const void*)ext;
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { g_nid = 0; return original(self, out, a2); }, [&] { g_nid = 0; return h2::impl::ZEngineDataBase_CalcCacheFileName(self, nullptr, out, a2); });
    }
}
