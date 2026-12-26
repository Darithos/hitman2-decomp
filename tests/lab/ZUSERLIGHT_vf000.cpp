// Differential test: ZUSERLIGHT_vf000 (0x00443BC0) against the original code. Lab v2: the four direct callees are mocked (all __thiscall, RET 4, one stack argument):
//   0x005C1EF0  (ECX = C, the 3-float scratch vector IN THE FRAME; arg = 0.5f bits)  logs the 3 dwords of C BY VALUE (its address is a different stack address in each run) + the arg,
//               then rewrites C with scripted special floats (the real callee scales C in place) and, 1/4 of the time, switches this+8 to the other light object
//   0x005BBD00  (ECX = this+8, arg = &C)  logs ECX + C by value; half of the time it also scribbles C (the real one only reads it): data flow through C must match
//   0x005BBCC0  (ECX = this+8, arg = the length float's bits)  logs ECX + the bits; 1/4 of the time switches this+8 (the original re-reads it before every call)
//   0x005BA9B0  (ECX = this+8, arg = &C)  logs ECX + C by value, returns a full random EAX (the original returns it)
// The float inputs (this+0x30 and the scripted C values) include zeros, +-1, denormals, huge values, infinities, quiet and signalling NaNs: both sides run the very same x87 instruction
// sequences, so NaN payloads and rounding must agree bit for bit. Run at FNLAB_PC=24/53/64. The early path (no pointer at obj+0x68) must return obj (= this+8) in EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZUSERLIGHT_vf000.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_objs[2] = {nullptr, nullptr};
void MaybeSwitch() {
    if ((lab::ret32() & 3) == 0) lab::putp(g_self, 8, g_objs[lab::ret32() & 1]);
}
void Scribble3(void* p) {
    for (int k = 0; k < 3; ++k) lab::put32(p, k * 4, lab::specialF32(lab::g_env.ret));
}
uint32_t __fastcall MockZUL_5C1EF0(void* C, void*, uint32_t arg) {
    lab::rec(0x005C1EF0, nullptr, lab::get32(C, 0), lab::get32(C, 4), lab::get32(C, 8), arg);
    Scribble3(C);
    MaybeSwitch();
    return lab::ret32();
}
uint32_t __fastcall MockZUL_5BBD00(void* obj, void*, void* C) {
    lab::rec(0x005BBD00, obj, lab::get32(C, 0), lab::get32(C, 4), lab::get32(C, 8));
    if (lab::ret32() & 1) Scribble3(C);
    lab::put32(obj, 0x30, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall MockZUL_5BBCC0(void* obj, void*, uint32_t bits) {
    lab::rec(0x005BBCC0, obj, bits);
    MaybeSwitch();
    return lab::ret32();
}
uint32_t __fastcall MockZUL_5BA9B0(void* obj, void*, void* C) {
    lab::rec(0x005BA9B0, obj, lab::get32(C, 0), lab::get32(C, 4), lab::get32(C, 8));
    lab::put32(obj, 0x40, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00443BC0, 277, ZUSERLIGHT_vf000) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00443BC0;
    lab::CallMocks cm;
    cm.mock(0x005C1EF0, (void*)&MockZUL_5C1EF0);
    cm.mock(0x005BBD00, (void*)&MockZUL_5BBD00);
    cm.mock(0x005BBCC0, (void*)&MockZUL_5BBCC0);
    cm.mock(0x005BA9B0, (void*)&MockZUL_5BA9B0);
    cm.sites({0x00443C42, 0x00443C4F, 0x00443CBD, 0x00443CCA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t self[0x50], objA[0x90], objB[0x90];
    g_self = self;
    g_objs[0] = objA;
    g_objs[1] = objB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        uint8_t* const chosen = g_objs[c.rng.u32() & 1];
        lab::putp(self, 8, chosen);
        lab::put32(objA, 0x68, 0x1000u | c.rng.u32());                    // main path: a non-zero value at obj+0x68
        lab::put32(objB, 0x68, 0x1000u | c.rng.u32());
        if (c.rng.below(6) == 0) lab::put32(chosen, 0x68, 0);             // early exit: EAX = obj
        lab::put32(self, 0x30, (c.rng.below(3) == 0) ? c.rng.u32() : lab::specialF32(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZUSERLIGHT_vf000(self, nullptr); });
    }
}
