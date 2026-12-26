// Differential test: ZIKLNKOBJ_vf217 (0x00470AD0) against the original code, with mocks that log and rewrite the two stack vectors (no NaN inputs, see canonF).
#include "lab.h"
#include "../../src/engine/ZIKLNKOBJ_vf217.cpp"

namespace {
// Float bit patterns for the x87 expressions below: ordinary values, zeros, +-1, denormal, huge and infinities -- but no NaN inputs (two NaNs with
// different payloads meet differently at x87 and SSE; a NaN made by Inf-Inf or 0*Inf is always the same default NaN in both).
float canonF(lab::Rng& r) {
    static const uint32_t k[] = {0x00000000, 0x80000000, 0x3F800000, 0xBF800000, 0x00000001, 0x7F7FFFFF, 0xFF7FFFFF, 0x7F800000, 0xFF800000, 0x40000000, 0x3F000000, 0x00800000};
    if (r.below(3) == 0) { float f; const uint32_t v = k[r.below(sizeof k / sizeof k[0])]; memcpy(&f, &v, 4); return f; }
    return r.f(-100.0f, 100.0f);
}

// slot 36 / 165 / 35: the two 12-byte vectors live on the caller's stack, so they are logged by value; slots 36 and 35 sometimes rewrite their vector
void __fastcall Slot36(void* self, void*, uint32_t* v) {
    lab::rec(36, self, v[0], v[1], v[2]);
    if (lab::ret32() & 1) for (int k = 0; k < 3; ++k) v[k] = lab::ret32();
}
int32_t __fastcall Slot165(void* self, void*, const uint32_t* v) {
    lab::rec(165, self, v[0], v[1], v[2]);
    return (int32_t)(lab::ret32() % 5) - 1;                         // -1 .. 3
}
void __fastcall Slot35(void* self, void*, float* v) {
    lab::rec(35, self, v[0], v[1], v[2]);
    if (lab::ret32() % 4 != 0) for (int k = 0; k < 3; ++k) v[k] = canonF(lab::g_env.ret);
}
} // namespace

LAB_TEST(0x00470AD0, 222, ZIKLNKOBJ_vf217) {
    typedef void*(__thiscall * Fn)(void*, void*, const void*, const void*);   // EAX = out (arg1)
    const Fn original = (Fn)0x00470AD0;
    lab::MockVT vt;
    vt.set(36, (void*)&Slot36);
    vt.set(165, (void*)&Slot165);
    vt.set(170, (void*)&lab::MockPtr<170>::fn);
    vt.set(35, (void*)&Slot35);
    alignas(16) uint8_t self[0x40], owner[0x20], table[0x100], q[0x10], d[0x10], out[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(table, sizeof table);
    sc.add(q, sizeof q);
    sc.add(d, sizeof d);
    sc.add(out, sizeof out);
    lab::g_retPtrs = {table};
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, table, sizeof table);
        lab::fill(c.rng, q, sizeof q);
        lab::fill(c.rng, d, sizeof d);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x8, owner);
        for (unsigned k = 0; k < 3; ++k) {
            lab::putF(owner, 4 * k, canonF(c.rng));                // l2 starts as the owner's first three floats unless slot 35 rewrites it
            lab::putF(d, 4 * k, canonF(c.rng));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return (uint32_t)((uint8_t*)original(self, out, q, d) - out); },                       // offset into `out`: 0 when it returns arg1
                  [&] { return (uint32_t)((uint8_t*)h2::impl::ZIKLNKOBJ_vf217(self, nullptr, out, q, d) - out); });
    }
}
