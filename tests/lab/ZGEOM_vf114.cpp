// Differential test: ZGEOM_vf114 (0x0043C5F0) against the original code. Direct calls and the virtual slot are mocked:
//  * this slot 112 (+0x1C0, __thiscall, args (&sa, a1), RET 8): writes the whole 0x80-byte local string;
//  * 0x005B2900 (ZString ctor), 0x005B3060 (c_str), 0x005B28D0 (dtor), 0x005B2980 (ZString(const char*)), 0x005B2B60 (operator= on a local), 0x005B2A60 (operator= on the caller's string):
//    the mocks log a HASH OF THE STRING'S BYTES instead of a stack address (the frames of the original and of ours differ), so passing the wrong string shows up, and fill the whole
//    0x80-byte object they are the callee of (R2);
//  * 0x005B3060 returns a pointer into a test buffer g_buf and 0x005A0E90 (strrchr, cdecl) returns 0 or a pointer inside g_buf: the original writes 0 and then '/' at that pointer, and
//    the second strrchr mock hashes g_buf, so the temporary NUL is observable (and the restore is compared in the post-state).
// The caller's output string `out` is a Scene block (the callees write it). The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf114.cpp"

namespace {
alignas(16) uint8_t g_buf[0x40];
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
void logObj(const void* p, size_t n = 0x80) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    const size_t room = static_cast<const uint8_t*>(t->StackBase) - static_cast<const uint8_t*>(p);
    if (room < n) n = room;
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(h);
}
void fillObj(void* p, size_t n) {                                      // the callee writes the whole object: a few random dwords, the rest one random byte
    for (size_t k = 0; k < 8 * 4 && k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32());
    memset(static_cast<uint8_t*>(p) + 32, static_cast<int>(lab::ret32() & 0xFF), n - 32);
}
uint32_t __fastcall M112(void* self, void*, void* str, uint32_t a1) {
    lab::rec(112, self, a1);
    fillObj(str, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B2900(void* self, void*) {
    lab::rec(0x005B2900, nullptr);
    fillObj(self, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B3060(void* self, void*) {
    lab::rec(0x005B3060, nullptr);
    logObj(self);
    const uint32_t r = lab::ret32();
    return lab::u32Of(g_buf + ((r >> 4) & 3));
}
uint32_t __cdecl M5A0E90(uint32_t s, uint32_t ch) {
    lab::rec(0x005A0E90, nullptr, s, ch);
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < sizeof g_buf; ++i) h = (h ^ g_buf[i]) * 16777619u;
    lab::g_env.log.push_back(h);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return 0u;
    return lab::u32Of(g_buf + ((r >> 8) % 0x30));
}
uint32_t __fastcall M5B2980(void* self, void*, uint32_t p) {
    lab::rec(0x005B2980, nullptr, p);
    fillObj(self, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B2B60(void* self, void*, void* src) {
    lab::rec(0x005B2B60, nullptr);
    logObj(self);
    logObj(src);
    fillObj(self, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B2A60(void* self, void*, void* src) {
    lab::rec(0x005B2A60, self);                                        // the caller's string: a Scene block, not a stack address
    logObj(src);
    fillObj(self, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(self);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0043C5F0, 391, ZGEOM_vf114) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043C5F0;
    lab::CallMocks cm;
    cm.mock(0x005B2900, (void*)&M5B2900);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005A0E90, (void*)&M5A0E90);
    cm.mock(0x005B2980, (void*)&M5B2980);
    cm.mock(0x005B2B60, (void*)&M5B2B60);
    cm.mock(0x005B2A60, (void*)&M5B2A60);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x0043C61A, 0x0043C647, 0x0043C64D, 0x0043C669, 0x0043C66F, 0x0043C683, 0x0043C69D, 0x0043C6B6, 0x0043C6D2, 0x0043C6E6, 0x0043C6FC, 0x0043C718, 0x0043C729, 0x0043C73F,
              0x0043C758});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vt;
    vt.set(112, (void*)&M112);
    alignas(16) uint8_t obj[2][0x20];
    alignas(16) uint8_t outs[2][0x90];                                 // the caller's ZString (0x80 bytes) + guard bytes
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(outs[0], sizeof outs[0]);
    sc.add(outs[1], sizeof outs[1]);
    sc.add(g_buf, sizeof g_buf);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, outs[0], sizeof outs[0]);
        lab::fill(c.rng, outs[1], sizeof outs[1]);
        for (size_t k = 0; k < sizeof g_buf; ++k) g_buf[k] = static_cast<uint8_t>(1 + c.rng.u32() % 250);   // non-zero bytes: the temporary NUL is visible
        void* const self = obj[c.rng.u32() & 1];
        lab::putp(self, 0, vt.slot);
        void* const out = outs[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, lab::u32Of(out), a1); }, [&] { return h2::impl::ZGEOM_vf114(self, nullptr, lab::u32Of(out), a1); });
    }
}
