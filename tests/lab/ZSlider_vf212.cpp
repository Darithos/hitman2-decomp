// Differential test: ZSlider_vf212 (0x004C37B0) against the original code. EAX is compared in all 32 bits (the caller's EAX comes back on the wrapped-pointer path, supplied through
// lab::EaxThunk; every other path returns the last list-iterator result).
//
// Mocks: the list object L = this + 0xC8 has a vtable with slot 18 (rewind), 20 (next), 17 (remove current); each receives the pointer to the original's 12-byte local `cookie` and
// scribbles three random dwords through it (cookie[0] is zero about a third of the time, forced zero after 8 iterations so the loop ends). The pointer is a stack address (different in the
// two runs), so the mocks log whether it is the SAME pointer as the first one (slot 18) and the three dwords behind it (once initialised): the version must use one 12-byte local.
//   0x00424330 GeomRefToPtr (__thiscall, 1 arg): logs helper (= [g_pSysInterface+0x98]) and the value; returns one of three object blocks R0..R2 or 0 (1 in 5)
//   R vtable: slot 115 (0x20002D; AL decides) MockZ, slot 149 (s + 1) MockU32, slot 150 (0x006A537C, s) MockU32: the 0x006A537C argument is the ADDRESS of a global in both runs
// Drives: this == 0xFFFFFF38 (L wraps to 0: the original returns the caller's EAX), cookie[0] == 0 after the first next, R null / AL zero (remove current), '%' / other first byte of s.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/ZSlider_vf212.cpp"

namespace {
uint8_t* g_Rs[3];
uint32_t* g_cookie = nullptr;
bool g_init = false;
int g_iters = 0;

void scribble(uint32_t* p) {
    const uint32_t k = lab::ret32();
    p[0] = (k % 3 == 0 || g_iters >= 8) ? 0u : (lab::ret32() | 1u);
    p[1] = lab::ret32();
    p[2] = lab::ret32();
}
void logCookie(uint32_t slot, void* self, uint32_t* p) {
    lab::rec(slot, self, p == g_cookie ? 1u : 0u);
    if (g_init) { lab::g_env.log.push_back(p[0]); lab::g_env.log.push_back(p[1]); lab::g_env.log.push_back(p[2]); }
}
uint32_t __fastcall M18(void* self, void*, uint32_t* p) {
    g_cookie = p;
    g_init = false;
    logCookie(18, self, p);
    scribble(p);
    g_init = true;
    return lab::ret32();
}
uint32_t __fastcall M20(void* self, void*, uint32_t* p) {
    ++g_iters;
    logCookie(20, self, p);
    scribble(p);
    return lab::ret32();
}
uint32_t __fastcall M17(void* self, void*, uint32_t* p) {
    logCookie(17, self, p);
    scribble(p);
    return lab::ret32();
}
uint32_t __fastcall M424330(void* self, void*, uint32_t v) {
    lab::rec(0x00424330, self, v);
    const uint32_t r = lab::ret32();
    return (r % 5 == 0) ? 0u : (uint32_t)(uintptr_t)g_Rs[(r >> 8) % 3];
}
void reset() { g_cookie = nullptr; g_init = false; g_iters = 0; }
} // namespace

LAB_TEST(0x004C37B0, 179, ZSlider_vf212) {
    typedef uint32_t(__thiscall * Fn)(void*, const uint8_t*);
    lab::EaxThunk th(0x004C37B0);
    const Fn original = th.as<Fn>();
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x004C37F5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t R0[0x40], R1[0x40], R2[0x40];
    alignas(16) uint8_t str[0x20];
    g_Rs[0] = R0; g_Rs[1] = R1; g_Rs[2] = R2;
    lab::MockVT vtL, vtR;
    vtL.set(18, (void*)&M18);
    vtL.set(20, (void*)&M20);
    vtL.set(17, (void*)&M17);
    vtR.set(115, (void*)&lab::MockZ<115, U>::fn);
    vtR.set(149, (void*)&lab::MockU32<149, U>::fn);
    vtR.set(150, (void*)&lab::MockU32<150, U, U>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(R0, sizeof R0);
    sc.add(R1, sizeof R1);
    sc.add(R2, sizeof R2);
    sc.add(str, sizeof str);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, R0, sizeof R0);
        lab::fill(c.rng, R1, sizeof R1);
        lab::fill(c.rng, R2, sizeof R2);
        lab::fill(c.rng, str, sizeof str);
        sys.fill(c.rng);
        lab::putp(self, 0xC8, vtL.slot);
        lab::putp(R0, 0, vtR.slot);
        lab::putp(R1, 0, vtR.slot);
        lab::putp(R2, 0, vtR.slot);
        if (i & 1) str[0] = 0x25;
        else { uint8_t b = (uint8_t)c.rng.u32(); if (b == 0x25) b = 0x26; str[0] = b; }
        const uint32_t k = c.rng.u32();
        th.set(k);
        const bool wrap = (i % 50) == 7;
        void* const thisp = wrap ? (void*)(uintptr_t)0xFFFFFF38u : (void*)self;
        lab::Both(c, sc, c.rng.u32(), [&] { reset(); return original(thisp, str); }, [&] { reset(); return h2::impl::ZSlider_vf212(thisp, k, str); });
    }
}
