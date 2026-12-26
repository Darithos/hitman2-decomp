// Differential test: ZTreeGroup_vf180 (0x004563D0) against the original code. Lab v2:
//   * slot 190 of `this` is a vtable mock (zero about half of the time),
//   * 0x005C83A0 (__thiscall, no stack args) and 0x005C82D0 (__thiscall thunk to 0x005C8220, three stack args, RET 0xC) receive pointers into the original's 0x2068-byte local
//     block; the mocks write into the WHOLE region behind those pointers (the first scribbles over everything behind the collector S, the second writes the hit count at
//     S+0x4C, the hit array from S+0x54 and garbage after it) and log the DEFINED fields of S, the 3-float sum and the other arguments by value (never the addresses),
//   * 0x00455E00 (custom convention: ECX = a1, EDX = the hit node, five stack args, RET 0x14) is a call mock that logs ECX, EDX and all five arguments and returns a junk-filled EAX
//     with a scripted AL: the original ORs only the AL bytes and returns (count & 0xFFFFFF00) | accumulated AL, which is compared in full.
// Hit counts include 0, small values, and (outside the traced iterations, for speed) values with bits 8..10 set up to the 2048-entry capacity of the array.
// The vectors a3 / a4 hold random floats incl. +-0, +-inf and denormals but no NaN (x87 and SSE disagree on which payload wins when two NaNs meet).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf180.cpp"

namespace {
alignas(16) uint8_t g_self[0x40], g_flagObj[0x80], g_a3[0x20], g_a4[0x20];
bool g_allowLarge = false;
bool g_tracedRun = false;                                   // the call in progress is the original under the single-step trace
// The two big mocks fill 8 KB each; stepping through that instruction by instruction would take minutes, so they switch the trace off while they run.
struct Untrace {
    bool on;
    Untrace() : on(g_tracedRun) { if (on) lab::TraceOff(); }
    ~Untrace() { if (on) lab::TraceOn(); }
};

float nanFree(lab::Rng& r) {
    for (;;) {
        const uint32_t v = lab::specialF32(r);
        if ((v & 0x7F800000u) == 0x7F800000u && (v & 0x007FFFFFu) != 0) continue;
        float f; memcpy(&f, &v, 4); return f;
    }
}

// 0x005C83A0(S): the real one writes 1.0f at S+0; the mock writes a scripted value there and scribbles over the whole rest of the local block behind S
uint32_t __fastcall Init5C83A0(void* S, void*) {
    Untrace ut;
    lab::rec(0x005C83A0, nullptr);
    for (uint32_t k = 0; k < 0x2054; k += 4) lab::put32(S, k, lab::ret32());
    return lab::ret32();
}
// 0x005C82D0(S, a3, sum): logs the defined part of S and the sum, then writes the count, the hits and garbage after them
uint32_t __fastcall Query5C82D0(void* owner, void*, void* S, const void* a3, const void* sum) {
    Untrace ut;
    lab::rec(0x005C82D0, owner, a3);
    lab::g_env.log.push_back(lab::get32(S, 0x00));
    lab::g_env.log.push_back(lab::get32(S, 0x04));
    lab::g_env.log.push_back(lab::get32(S, 0x44) - (uint32_t)(uintptr_t)S);        // hit array start, relative to S
    lab::g_env.log.push_back(lab::get32(S, 0x48) - (uint32_t)(uintptr_t)S);        // end of the block, relative to S
    lab::g_env.log.push_back(lab::get32(S, 0x4C));
    lab::g_env.log.push_back(lab::get32(S, 0x50));
    for (int k = 0; k < 12; ++k) lab::g_env.log.push_back(((const uint8_t*)sum)[k]);
    for (uint32_t k = 0x54; k < 0x2054; k += 4) lab::put32(S, k, lab::ret32());
    const uint32_t m = lab::ret32();
    uint32_t count;
    const uint32_t sel = (m >> 8) % 24;
    if (g_allowLarge && sel >= 22) {
        static const uint32_t big[] = {255, 256, 257, 511, 512, 513, 1000, 1024, 1025, 2000, 2047, 2048};
        count = big[(m >> 16) % (sizeof big / sizeof big[0])];
    } else if (sel < 3) count = 0;
    else if (sel < 16) count = 1 + (m >> 16) % 6;
    else count = 7 + (m >> 16) % 34;
    lab::put32(S, 0x4C, count);
    return lab::ret32();
}
// 0x00455E00: ECX = a1, EDX = hit node, stack: p1..p5 (RET 0x14); AL scripted, upper bytes junk
uint32_t __fastcall Hit455E00(void* a1, void* hit, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5) {
    lab::rec(0x00455E00, a1, hit, p1, p2, p3, p4, p5);
    static const uint8_t al[] = {0, 0, 1, 2, 0x80, 4};
    const uint32_t r = lab::ret32();
    return (lab::ret32() & 0xFFFFFF00u) | al[r % (sizeof al / sizeof al[0])];
}
}

LAB_TEST(0x004563D0, 290, ZTreeGroup_vf180) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, void*, void*, uint32_t, uint32_t, uint32_t);   // 7 stack args, RET 0x1C
    const Fn original = (Fn)0x004563D0;
    lab::MockVT vt;
    vt.set(190, (void*)&lab::MockZ<190>::fn);
    lab::CallMocks cm;
    cm.mock(0x005C83A0, (void*)&Init5C83A0);
    cm.mock(0x005C82D0, (void*)&Query5C82D0);
    cm.mock(0x00455E00, (void*)&Hit455E00);
    cm.sites({0x0045641F, 0x00456496, 0x004564CA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_flagObj, sizeof g_flagObj);
    sc.add(g_a3, sizeof g_a3);
    sc.add(g_a4, sizeof g_a4);
    for (int i = 0; i < 8000; ++i) {
        g_allowLarge = c.traced >= 3000;
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_flagObj, sizeof g_flagObj);
        lab::putp(g_self, 0, vt.slot);
        lab::putp(g_self, 8, g_flagObj);
        uint32_t fl = lab::get32(g_flagObj, 0x3C);
        fl = (c.rng.below(5) == 0) ? (fl | 0x400u) : (fl & ~0x400u);                  // bit 10 set -> early return
        lab::put32(g_flagObj, 0x3C, fl);
        for (int k = 0; k < 6; ++k) { const float f = nanFree(c.rng); lab::putF(k < 3 ? g_a3 : g_a4, 4 * (k % 3), f); }
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32(), a7 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { g_tracedRun = !g_allowLarge; return original(g_self, (void*)(uintptr_t)a1, a2, g_a3, g_a4, a5, a6, a7); },
                  [&] { g_tracedRun = false; return h2::impl::ZTreeGroup_vf180(g_self, nullptr, (void*)(uintptr_t)a1, a2, g_a3, g_a4, a5, a6, a7); });
    }
}
