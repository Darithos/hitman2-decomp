// Differential test: ZGROUP_vf164 (0x00441790) against the original code: flag in both states, the swapped vectors and the linked nodes are compared bit by bit.
#include "lab.h"
#include "../../src/engine/ZGROUP_vf164.cpp"

namespace {
// Float bit patterns for the x87 chains below: ordinary values, zeros, +-1, denormal, huge and infinities -- but no NaN inputs (two NaNs with different
// payloads meet differently at x87 and SSE; a NaN made by Inf-Inf or 0*Inf is always the same default NaN in both).
float canonF(lab::Rng& r) {
    static const uint32_t k[] = {0x00000000, 0x80000000, 0x3F800000, 0xBF800000, 0x00000001, 0x7F7FFFFF, 0xFF7FFFFF, 0x7F800000, 0xFF800000, 0x40000000, 0x3F000000, 0x00800000};
    if (r.below(3) == 0) { float f; const uint32_t v = k[r.below(sizeof k / sizeof k[0])]; memcpy(&f, &v, 4); return f; }
    return r.f(-100.0f, 100.0f);
}
} // namespace

LAB_TEST(0x00441790, 279, ZGROUP_vf164) {
    // EAX: this->0x30 on the early exits (compared by value); on the full path the address of the function's own stack local `v` (not comparable by value:
    // nothing is compared there except that both values are stack addresses close to each other)
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00441790;
    lab::MockVT vt;
    vt.set(162, (void*)&lab::MockVoid<162, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x70], owner[0x60], node[3][0x70];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(node, sizeof node);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, node, sizeof node);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x8, owner);
        const uint32_t len = c.rng.below(4);                       // 0..3 linked nodes
        lab::putp(self, 0x50, (len == 0) ? nullptr : (void*)node[0]);
        for (uint32_t k = 0; k < 3; ++k) lab::putp(node[k], 0x60, (k + 1 < len) ? (void*)node[k + 1] : nullptr);
        const bool ordinary = c.rng.below(3) != 0;
        for (unsigned k = 0; k < 6; ++k) lab::putF(owner, 0x24 + 4 * k, ordinary ? c.rng.f(-100.0f, 100.0f) : canonF(c.rng));
        for (auto& n : node) for (unsigned k = 0; k < 3; ++k) lab::putF(n, 0x24 + 4 * k, ordinary ? c.rng.f(-100.0f, 100.0f) : canonF(c.rng));
        // the argument is a stack dword; only its low byte counts
        const uint32_t arg = (c.rng.u32() & 0xFFFFFF00u) | ((c.rng.below(2) == 0) ? 0u : (1u + c.rng.below(255)));
        // full path (vf162 called, vectors swapped) when the flag is not yet in the requested state; then EAX is a stack address
        const bool want = (arg & 0xFFu) != 0;
        const bool have = (lab::get32(self, 0x30) & 0x40000000u) != 0;
        const bool full = (want != have);
        uint32_t eo = 0, em = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return eo = original(self, arg); }, [&] { return em = h2::impl::ZGROUP_vf164(self, nullptr, want); },
                  full ? 0u : 0xFFFFFFFFu);
        if (full) {
            const uint32_t d = eo > em ? eo - em : em - eo;
            c.eq32(1, d < 0x1000u ? 1u : 0u, "both EAX values are nearby stack addresses");
        }
    }
}
