// Differential test: ZGROUP_vf153 (0x00440650) against the original code; the dead stack computations are covered by running both branches of the constant compare.
// EAX: on the "equal" path (second pair skipped) (vf0 result & 0xFFFF0000) | x87 status word -- compared in full after `fnclex` (the sticky exception bits then
// come from the dead arithmetic only); on the other path the address of the function's own stack local, which cannot be compared by value: nothing is compared
// for it except that both addresses are close to each other (nearby stack frames). On both paths the FPU status word AFTER the call is compared as well
// (it carries the sticky flags of all dead computations that ran, and the TOP field: the x87 stack must be balanced).
// The operand vectors are often crafted so that a sum and a difference raise DIFFERENT exceptions (cancellation, inf +- inf, overflow, denormals): then a
// missing or misplaced dead computation changes the status word.
#include "lab.h"
#include "../../src/engine/ZGROUP_vf153.cpp"

namespace {
void clearX87() { __asm { fnclex } }
uint32_t readX87Status() {
    uint32_t sw;
    __asm {
        fnstsw ax
        movzx eax, ax
        mov sw, eax
    }
    return sw;
}
// operand pairs (a at +0x30.., b at +0x40..) where a + b and a - b differ in their exceptions
void craftOperand(lab::Rng& r, uint32_t& a, uint32_t& b) {
    static const uint32_t p[][2] = {
        {0x3F800001u, 0xBF800000u},   // (1 + 2^-23) + (-1): exact sum, inexact difference
        {0x3F800001u, 0x3F800000u},   // exact difference, inexact sum
        {0x7F800000u, 0x7F800000u},   // inf + inf exact, inf - inf invalid
        {0x7F800000u, 0xFF800000u},   // inf + -inf invalid, inf - -inf exact
        {0x7F7FFFFFu, 0x7F7FFFFFu},   // sum overflows, difference 0
        {0x7F7FFFFFu, 0xFF7FFFFFu},   // sum 0, difference overflows
        {0x00800000u, 0x00800000u},   // smallest normals
        {0x00000001u, 0x00000001u},   // denormal operands
        {0x00800001u, 0x00800000u},   // tiny difference (denormal result)
        {0x7FA00000u, 0x3F800000u},   // signalling NaN
        {0x7FC00000u, 0x3F800000u},   // quiet NaN
        {0x3F800000u, 0x3F800000u},   // exact both
        {0x3F800000u, 0x33800000u},   // 1 and 2^-24: inexact both
    };
    const uint32_t k = r.below(sizeof p / sizeof p[0]);
    a = p[k][0];
    b = p[k][1];
    if (r.coin()) { const uint32_t t = a; a = b; b = t; }
}
} // namespace

LAB_TEST(0x00440650, 287, ZGROUP_vf153) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00440650;
    lab::MockVT vt;
    vt.set(0, (void*)&lab::MockU32<0>::fn);                           // its result reaches EAX (upper half) on the equal path
    const uint32_t K = lab::get32((const void*)0x0063B7F0, 0);       // the constant the original compares this->0x8->0x4C with
    float kf;
    memcpy(&kf, &K, 4);
    alignas(16) uint8_t self[0x40], owner[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x8, owner);
        if (c.rng.below(3) != 0) {                                    // crafted vectors for the dead arithmetic (a at +0x30, b at +0x40)
            for (uint32_t k = 0; k < 3; ++k) {
                uint32_t a, b;
                if (c.rng.coin()) craftOperand(c.rng, a, b); else { a = lab::specialF32(c.rng); b = lab::specialF32(c.rng); }
                lab::put32(owner, 0x30 + 4 * k, a);
                lab::put32(owner, 0x40 + 4 * k, b);
            }
        }
        static const uint32_t extra[] = {0x7FC00000u, 0x80000000u, 0u, 0x3F800000u};
        const uint32_t k = c.rng.below(6);
        lab::put32(owner, 0x4C, (k <= 2) ? K : (k == 3) ? K + 1 : extra[c.rng.below(4)]);   // equal to the constant (skips the second pair), or not
        float f4c;
        memcpy(&f4c, owner + 0x4C, 4);
        const bool equalPath = (f4c == kf);                          // ordered and equal: the original takes the early `jnp` exit
        uint32_t eo = 0, em = 0, swo = 0, swm = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87(); eo = original(self); swo = readX87Status(); return eo; },
                  [&] { clearX87(); em = h2::impl::ZGROUP_vf153(self, nullptr); swm = readX87Status(); return em; },
                  equalPath ? 0xFFFFFFFFu : 0u);
        c.eq32(swo, swm, "x87 status word after the call");
        if (!equalPath) {
            const uint32_t d = eo > em ? eo - em : em - eo;
            c.eq32(1, d < 0x1000u ? 1u : 0u, "both EAX values are nearby stack addresses");
        }
    }
}
