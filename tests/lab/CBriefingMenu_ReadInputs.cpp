// Differential test: CBriefingMenu_ReadInputs (0x0052DFD0, thiscall, RET 4; full EAX compared) against the original code.
// Mocks (all thiscall, ECX logged): 0x005C1630 (RET 0) writes a scripted string (0..0x5F random non-zero bytes + NUL) into its own buffer and returns it;
// 0x005C1430 (RET 0) a random dword; 0x005C1330 (RET 0) zero / non-zero; 0x004206E0 (RET 16, four arguments logged) a random full EAX.
// The reader `db` holds at dword 0 a pointer to a type byte: 3, 0x43, 0xC3 (low 6 bits = 3), 0xFF, 0x3F or random (both branches of the type test).
// Globals: g_pSysInterface (lab::SysIf, read six times) and the 0x80-byte buffer 0x006AFDE0 (written by the inlined strcpy; randomised, compared).
// Post-state: this (strings, dwords, bytes, words), the reader, the type byte block, the global buffer.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/CBriefingMenu_ReadInputs.cpp"

namespace {
alignas(16) uint8_t g_cbri_str[2][0x80];
uint32_t g_cbri_n = 0;
const uint8_t* __fastcall cbri_M1630(void* self, void*) {
    lab::rec(0x005C1630, self);
    uint8_t* s = g_cbri_str[g_cbri_n++ & 1];
    const uint32_t r = lab::ret32(), x = lab::ret32();         // few scripted values per call (a byte-per-ret32 fill is too slow under tracing)
    const uint32_t len = r % 0x60u;
    memset(s, static_cast<int>(((r >> 8) & 0x7Fu) | 0x20u), len);
    for (uint32_t k = 0; k < 4 && k < len; ++k) s[(x >> (8 * k)) % len] = static_cast<uint8_t>(((x >> (8 * k)) & 0xFFu) | 0x80u);
    s[len] = 0;
    return s;
}
} // namespace

LAB_TEST(0x0052DFD0, 458, CBriefingMenu_ReadInputs) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0052DFD0;
    lab::CallMocks cm;
    cm.mock(0x005C1630, (void*)&cbri_M1630);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x005C1330, (void*)&lab::MockZ<0x005C1330>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0052DFF2, 0x0052E00C, 0x0052E02A, 0x0052E040, 0x0052E052, 0x0052E081,
              0x0052E0C9, 0x0052E0EE, 0x0052E112, 0x0052E137, 0x0052E15C, 0x0052E180});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x700];
    alignas(16) uint8_t db[0x10], P[0x10];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(db, sizeof db);
    sc.add(P, sizeof P);
    sc.add(g_cbri_str, sizeof g_cbri_str);
    sys.declare(sc);
    sc.global(0x006AFDE0, 0x80);
    static const uint8_t kType[] = {0x03, 0x43, 0xC3, 0xFF, 0x3F, 0x83};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, db, sizeof db);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, g_cbri_str, sizeof g_cbri_str);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(db, 0, P);
        const uint32_t r = c.rng.u32() % 8u;
        if (r < 6) P[0] = kType[r];
        g_cbri_n = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { g_cbri_n = 0; return original(self, db); },
                  [&] { g_cbri_n = 0; return h2::impl::CBriefingMenu_ReadInputs(self, nullptr, db); });
    }
}
