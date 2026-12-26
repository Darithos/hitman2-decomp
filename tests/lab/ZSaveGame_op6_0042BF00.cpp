// Differential test: ZSaveGame_op6_0042BF00 (0x0042BF00) against the original code. Virtual slot 4 (write(ptr, n)) is mocked; it logs n and the bytes ptr refers to (so the
// original's stack-slot pointer is compared by value). Paths: str == NULL (4 zero bytes are written), and strings of length 0..60 (repne scasb: length + 1 is written first as a
// dword, then the string with that count). The mock also overwrites the length slot through the pointer after the first call in about half of the cases: the original re-reads its
// argument slot, so the second count is the NEW value (and the second write logs bytes up to that count); a reimplementation that keeps the old count fails the log comparison.
#include "lab.h"
#include "../../src/game/ZSaveGame_op6_0042BF00.cpp"

namespace {
bool g_first = true;
bool g_modify = false;
uint32_t g_newval = 0;
uint32_t __fastcall WriteMock(void* self, void*, const void* p, uint32_t n) {
    lab::rec(4, self, n);
    for (uint32_t i = 0; i < n && i < 64; ++i) lab::g_env.log.push_back(static_cast<const uint8_t*>(p)[i]);
    if (g_first && g_modify && n == 4) {
        g_first = false;
        memcpy((void*)p, &g_newval, 4);                                                  // writes through the pointer into the caller's slot
    }
    g_first = false;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042BF00, 88, ZSaveGame_op6_0042BF00) {
    typedef void*(__thiscall * Fn)(void*, const char*);                                 // RET 4, returns this
    const Fn original = (Fn)0x0042BF00;
    lab::MockVT vt;
    vt.set(4, (void*)&WriteMock);
    alignas(16) uint8_t self[0x40];
    alignas(16) static char sbuf[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sbuf, sizeof sbuf);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::fill(c.rng, sbuf, sizeof sbuf);
        for (int k = 0; k < (int)sizeof sbuf; ++k) if (sbuf[k] == 0) sbuf[k] = 'a';       // no stray NULs: the length is set explicitly
        uint32_t len = c.rng.u32() % 61;
        if ((i & 7) == 0) len = c.rng.u32() % 6;
        const uint32_t off = c.rng.u32() & 7;
        sbuf[off + len] = 0;
        const char* const str = (c.rng.u32() % 6 == 0) ? nullptr : sbuf + off;
        g_modify = (c.rng.u32() & 1) != 0;
        g_newval = c.rng.u32() % 80;                                                     // 0..79 (also more than the 64 logged bytes)
        lab::Both(c, sc, c.rng.u32(), [&] { g_first = true; return original(self, str); }, [&] { g_first = true; return h2::impl::ZSaveGame_op6_0042BF00(self, nullptr, str); });
    }
}
