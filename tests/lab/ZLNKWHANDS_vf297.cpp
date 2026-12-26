// Differential test: ZLNKWHANDS_vf297 (0x00482590) against the original code.
// EAX is compared in full: (caller's EAX & 0xFFFF0000) | the x87 status word left by fnstsw ax; the caller's EAX comes through lab::EaxThunk and the sticky x87
// exception bits are cleared (fnclex) before both calls so the live status words are comparable.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZLNKWHANDS_vf297.cpp"

namespace {
// fnclex: clear the sticky x87 exception bits (inline asm is not allowed inside a lambda)
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }
} // namespace

LAB_TEST(0x00482590, 30, ZLNKWHANDS_vf297) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00482590);
    const Fn original = th.as<Fn>();
    static const uint32_t edge[] = {0x3E99999A, 0x3E999999, 0x3E99999B, 0, 0x80000000, 0x3F800000, 0xBF800000, 0x7FC00000, 0x7FA00000, 0x7F800000, 0xFF800000, 1};
    lab::Twin<0x210> t;
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        if (c.rng.below(4) != 0) t.set32(0x205, edge[c.rng.below(12)]);
        const uint32_t k = c.rng.u32();                            // the caller's EAX on entry
        th.set(k);
        const uint32_t ro = lab::Orig(c, [&] { clearX87Flags(); return original(t.a); });
        clearX87Flags();
        const uint32_t rm = h2::impl::ZLNKWHANDS_vf297(t.b, k);
        c.eq32(ro, rm, "EAX (entry EAX & 0xFFFF0000 | x87 status word)");
        c.same(t, "post-state");
    }
}
