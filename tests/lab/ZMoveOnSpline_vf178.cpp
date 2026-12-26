// Differential test: ZMoveOnSpline_vf178 (0x00592B30) against the original code: every combination of the two flags and of the scripted vf6 results around both thresholds (NaN included).
// EAX is compared fully (all 32 bits) on every path: the caller's EAX on entry comes from lab::EaxThunk, the vf6 mock leaves a scripted EAX (the original reads the
// upper half of it through FNSTSW AX), the vf72 mock returns a scripted value, and both lambdas start with FNCLEX so the sticky x87 status bits start equal.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/player/ZMoveOnSpline_vf178.cpp"

namespace {
float g_vals[2];
uint32_t g_eaxVals[2];
uint32_t g_eaxNow = 0;
uint32_t g_call = 0;
// slot 6 of the object at this->0x5C: the scripted floats of the case (the first one for the first check, the second one for the second check) in ST0,
// and a scripted EAX (the original keeps its upper 16 bits in the result of the check)
float __fastcall Slot6Inner(void* self, void*) {
    lab::rec(6, self);
    const uint32_t i = g_call++ & 1;
    g_eaxNow = g_eaxVals[i];
    return g_vals[i];
}
__declspec(naked) void Slot6() {
    __asm {
        call Slot6Inner
        mov eax, g_eaxNow
        ret
    }
}
__declspec(noinline) void ClearX87() { __asm { fnclex } }
} // namespace

LAB_TEST(0x00592B30, 127, ZMoveOnSpline_vf178) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00592B30);
    const Fn original = th.as<Fn>();
    lab::MockVT vtThis, vtObj;
    vtThis.set(72, (void*)&lab::MockU32<72, const void*, uint32_t, uint32_t>::fn);   // its result reaches EAX
    vtObj.set(6, (void*)&Slot6);
    const float K = *reinterpret_cast<const float*>(0x0063B628);   // the constant of the second check
    alignas(16) uint8_t self[0x1B0], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    auto pick = [&](float T) {
        const uint32_t k = c.rng.below(12);
        switch (k) {
            case 0: return T;
            case 1: return T - 1.0f;
            case 2: return T + 1.0f;
            case 3: return K;
            case 4: return K - 1.0f;
            case 5: return K + 1.0f;
            case 6: { const uint32_t v = 0x7FC00000u; float f; memcpy(&f, &v, 4); return f; }
            case 7: { const uint32_t v = c.rng.u32(); float f; memcpy(&f, &v, 4); return f; }
            default: return c.rng.f(-3.0f, 3.0f);
        }
    };
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(self, 0x5C, obj);
        lab::putp(obj, 0, vtObj.slot);
        float T;
        uint32_t Tb;
        if (c.rng.below(10) == 0) { Tb = c.rng.below(2) ? 0x7FC00000u : c.rng.u32(); memcpy(&T, &Tb, 4); }   // now and then a NaN / random threshold
        else { T = c.rng.f(-2.0f, 2.0f); memcpy(&Tb, &T, 4); }
        lab::put32(self, 0xCC, Tb);
        if (c.rng.below(2) == 0) self[0xD0] = 0;
        if (c.rng.below(2) == 0) self[0xD1] = 0;
        g_vals[0] = pick(T);
        g_vals[1] = pick(T);
        g_eaxVals[0] = c.rng.u32();
        g_eaxVals[1] = c.rng.u32();
        const uint32_t k = c.rng.u32();                            // the caller's EAX on entry
        th.set(k);
        auto run = [&](auto&& f) { g_call = 0; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { ClearX87(); return run([&] { return original(self); }); },
                  [&] { ClearX87(); return run([&] { return h2::impl::ZMoveOnSpline_vf178(self, k); }); });
    }
}
