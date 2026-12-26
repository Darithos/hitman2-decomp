// Differential test: FUN_0040ffb0 (0x0040FFB0, __thiscall, FOUR stack arguments RET 0x10: a1 / a2 unused, a3 = a char*, a4 = an out pointer) against the original code. 0x005B3060 (site 0x0040FFC5, thiscall plain RET, ECX = sys+0x120)
// returns the root string pointer (a scripted NUL-terminated test string of 0..60 chars). The globals 0x00683514 (word), 0x00683540 / 44 / 48 (dwords), 0x0068354C (byte), 0x00683550 / 54 (dwords),
// 0x00683558 (word) hold scripted constant text (non-zero characters with their terminating NULs placed as in the real strings: the original's own strlen scans would otherwise run into stack garbage).
// this has slot 19 (+0x4C, ONE argument = buf1: the mock logs the NUL-terminated string) and slot 12 (+0x30, TWO arguments: buf2 string, 0; its result is stored through a4). EAX = 0. [0x006A8C64] is a declared pointer global.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0040ffb0.cpp"

namespace {
const char* g_fcRoot = nullptr;
void fc_logStr(uint32_t id, void* self, const uint8_t* s) {
    lab::rec(id, self);
    for (int k = 0; k < 0x104 && s[k]; ++k) lab::g_env.log.push_back(s[k]);
    lab::g_env.log.push_back(0xEEEEEEEEu);
}
uint32_t __fastcall fc_M3060(void* self, void*) { lab::rec(0x005B3060, self); return (uint32_t)(uintptr_t)g_fcRoot; }
uint32_t __fastcall fc_slot19(void* self, void*, const uint8_t* buf) { fc_logStr(19, self, buf); return lab::ret32(); }
uint32_t __fastcall fc_slot12(void* self, void*, const uint8_t* buf, uint32_t z) { fc_logStr(12, self, buf); lab::rec(0x0C, nullptr, z); return lab::ret32(); }
uint32_t fc_chars(lab::Rng& r) {            // four non-zero characters
    uint32_t v = 0;
    for (int k = 0; k < 4; ++k) v |= (uint32_t)(0x21 + r.below(0x5A)) << (8 * k);
    return v;
}
void fc_str(lab::Rng& r, char* dst, uint32_t maxLen) {
    const uint32_t n = r.below(maxLen + 1);
    for (uint32_t k = 0; k < n; ++k) dst[k] = (char)(0x21 + r.below(0x5A));
    dst[n] = 0;
}
} // namespace

LAB_TEST(0x0040FFB0, 288, FUN_0040ffb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, const char*, uint32_t*);
    const Fn original = (Fn)0x0040FFB0;
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&fc_M3060);
    cm.sites({0x0040FFC5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(19, (void*)&fc_slot19);
    vt.set(12, (void*)&fc_slot12);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t sysblk[0x400];
    char root[0x80], a3buf[0x80];
    alignas(16) uint8_t outcell[0x10];
    g_fcRoot = root;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outcell, sizeof outcell);
    sc.globalPtr(0x006A8C64, sysblk, sizeof sysblk);
    sc.global(0x00683514, 2);
    sc.global(0x00683540, 0x10);
    sc.global(0x00683550, 8);
    sc.global(0x00683558, 2);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sysblk, sizeof sysblk);
        lab::fill(c.rng, outcell, sizeof outcell);
        lab::putp(self, 0, vt.slot);
        fc_str(c.rng, root, 60);
        fc_str(c.rng, a3buf, 60);
        sc.setG<uint16_t>(0x00683514, (uint16_t)0x005Cu);
        sc.setG<uint32_t>(0x00683540, fc_chars(c.rng));
        sc.setG<uint32_t>(0x00683544, fc_chars(c.rng));
        sc.setG<uint32_t>(0x00683548, fc_chars(c.rng));
        sc.setG<uint8_t>(0x0068354C, (uint8_t)0u);
        sc.setG<uint32_t>(0x00683550, fc_chars(c.rng));
        sc.setG<uint32_t>(0x00683554, fc_chars(c.rng));
        sc.setG<uint16_t>(0x00683558, (uint16_t)0x005Cu);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        uint32_t* const a4 = reinterpret_cast<uint32_t*>(outcell);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3buf, a4); },
                  [&] { return h2::impl::FUN_0040ffb0(self, nullptr, a1, a2, a3buf, a4); });
    }
}
