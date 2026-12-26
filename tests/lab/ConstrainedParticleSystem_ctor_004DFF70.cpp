// Differential test: ConstrainedParticleSystem_ctor_004DFF70 (0x004DFF70) against the original code. Direct calls mocked (callmock.h):
//  * 0x004DFA10 (cdecl allocator, 1 arg): the FIRST allocation of a run (the 0x34-byte particle records) returns a real test arena when the request fits it (count 1..8), else 0 or a fake
//    pointer; the 2nd and 3rd allocations return 0 about half of the time, else a fake pointer (they are only stored / passed to mocked callees). A null first result with count > 0
//    would fault in the original (page 0 cannot be mapped), so that combination is not driven; the null first result is driven through negative counts (no copy loop runs);
//  * 0x004DEF20 (thiscall record constructor): logs ECX;
//  * 0x004DF140 (thiscall, no args): a NAKED mock that preserves ECX and EDX like the real callee (the original keeps its loop pointer in ECX and the array pointer in EDX across it);
//  * 0x004E3D40: logs ECX (the original passes the leftover loop pointer).
// The arena (the particle records) is random, so the final copy loop (rec[0]=rec[0xC], rec[4]=rec[0x10], rec[8]=rec[0x14]) is compared byte by byte.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_ctor_004DFF70.cpp"

namespace {
alignas(16) uint8_t g_arena[0x34 * 9 + 0x20];
uint32_t __cdecl M4DFA10(uint32_t n) {
    const bool first = lab::g_env.log.empty();
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    if (first && n != 0 && n <= 0x34u * 8u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_arena));
    return (r & 1) ? (r | 2) : 0u;
}
void __fastcall H4DF140(void* self) { lab::rec(0x004DF140, self); }
__declspec(naked) void M4DF140() {          // __thiscall, no stack args, preserves ECX and EDX
    __asm {
        push edx
        push ecx
        call H4DF140
        pop  ecx
        pop  edx
        ret
    }
}
} // namespace

LAB_TEST(0x004DFF70, 379, ConstrainedParticleSystem_ctor_004DFF70) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004DFF70;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x004DEF20, (void*)&lab::MockU32<0x004DEF20>::fn);
    cm.mock(0x004DF140, (void*)&M4DF140);
    cm.mock(0x004E3D40, (void*)&lab::MockU32<0x004E3D40>::fn);
    cm.sites({0x004DFFE7, 0x004E0007, 0x004E0032, 0x004E0050, 0x004E006F, 0x004E0080, 0x004E00D0});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x80];                       // object is 0x65 bytes; the tail and a second object are guards (EAX must follow ECX)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(g_arena, sizeof g_arena);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, g_arena, sizeof g_arena);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t mode = (c.rng.u32() % 3) == 0 ? 3u : c.rng.u32();
        const uint32_t pick = c.rng.below(6);
        uint32_t count;
        if (pick == 0) count = 0u;
        else if (pick == 1) {                               // negative counts (a huge unsigned size): the record loops must not run; keep count*4 negative or zero so no 2^30-iteration loop is built
            static const uint32_t neg[] = {0xFFFFFFFFu, 0xFFFFFFFEu, 0xFFFFFFFDu, 0xFFFFFFF8u, 0xC0000000u, 0xF0000000u, 0xFFFFFFF0u};
            count = neg[c.rng.below(7)];
        }
        else count = 1u + c.rng.below(8);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, mode, count); }, [&] { return h2::impl::ConstrainedParticleSystem_ctor_004DFF70(self, nullptr, mode, count); });
    }
}
