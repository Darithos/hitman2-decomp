// Differential test: FUN_0040a9f0 (0x0040A9F0, __thiscall, two stack arguments, RET 8) against the original code. Callees mocked: 0x0040AAB0 and 0x0040AAE0 (__thiscall, one argument, RET 4), 0x005B3060 (__thiscall,
// no argument: `mov eax,[ecx]`; the mock returns null for the first call in a quarter of the cases and otherwise a pointer to one of three NUL-terminated strings), 0x004DFA10 (operator new: __cdecl, one argument;
// returns a 128-byte block, the argument is logged). a1 is null in a quarter of the cases. The name strings are short (< 40 bytes) so that the copy fits the block, as in the game. EAX (= this) and the written
// header, the name copy and the descriptor dword are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0040a9f0.cpp"

namespace {
int g_a9Cnt;
alignas(16) uint8_t g_a9Str[3][48];
alignas(16) uint8_t g_a9Buf[128];
uint32_t __fastcall A9_Name(void* self, void*) {
    lab::rec(0x005B3060, self);
    const uint32_t r = lab::ret32();
    if (g_a9Cnt++ == 0 && (r & 3) == 0) return 0u;
    return (uint32_t)(uintptr_t)g_a9Str[(r >> 2) % 3];
}
uint32_t __cdecl A9_New(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return (uint32_t)(uintptr_t)g_a9Buf;
}
} // namespace

LAB_TEST(0x0040A9F0, 145, FUN_0040a9f0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0040A9F0;
    lab::CallMocks cm;
    cm.mock(0x0040AAB0, (void*)&lab::MockU32<0x0040AAB0, uint32_t>::fn);
    cm.mock(0x0040AAE0, (void*)&lab::MockU32<0x0040AAE0, uint32_t>::fn);
    cm.mock(0x005B3060, (void*)&A9_Name);
    cm.mock(0x004DFA10, (void*)&A9_New);
    cm.sites({0x0040AA24, 0x0040AA75, 0x0040AA2F, 0x0040AA3B, 0x0040AA59, 0x0040AA4C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], a1b[0x20], a2b[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1b, sizeof a1b);
    sc.add(a2b, sizeof a2b);
    sc.add(g_a9Str[0], sizeof g_a9Str);
    sc.add(g_a9Buf, sizeof g_a9Buf);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1b, sizeof a1b);
        lab::fill(c.rng, a2b, sizeof a2b);
        lab::fill(c.rng, g_a9Buf, sizeof g_a9Buf);
        for (int s = 0; s < 3; ++s) {
            const uint32_t len = c.rng.below(40);
            for (uint32_t k = 0; k < sizeof g_a9Str[s]; ++k) g_a9Str[s][k] = k < len ? (uint8_t)(1 + c.rng.below(250)) : 0;
        }
        void* const a1 = c.rng.below(4) == 0 ? nullptr : (void*)a1b;
        lab::Both(c, sc, c.rng.u32(), [&] { g_a9Cnt = 0; return original(self, a1, a2b); }, [&] { g_a9Cnt = 0; return h2::impl::FUN_0040a9f0(self, nullptr, a1, a2b); });
    }
}
