// Differential test: ZHITMAN2_vf280 (0x00517FF0) against the original code. Lab v2: all seven direct call sites are mocked (tests/lab/callmock.h) and the three virtual slots used
// (177 = class info of the argument object, 115 = flag test on it, 271 = on `this`) are vtable mocks. Every mock logs its `this` and arguments, so the order and arguments of every
// call are compared; every result that can reach EAX is random in all 32 bits (the original only tests AL of 0x00518130 and vf115, so their upper bits come back in EAX).
//  * the class-info blocks (what vf177 returns) have a random / zero name pointer at +4; the mocks of 0x00518130 and 0x005B2020 REWRITE those name pointers (sometimes), so a
//    reimplementation that fails to re-read [ci+4] after those calls (the original reads it again before each string compare) is caught; the default name (0x684A94) is used
//    whenever the pointer is zero;
//  * `this` byte +0x1143 (early exit, EAX = caller's upper bits | byte) via lab::EaxThunk; the argument object is null in some cases (original calls 0x00482EE0 with null);
//  * the two callees that can return WITHOUT writing EAX are NAKED mocks that do exactly that in some cases and log the EAX they were entered with: vf177 (a bare `ret`
//    implementation returns the EAX it got = the vtable pointer) and 0x00482EE0 (a null argument: only AL written, the upper bits are the EAX at entry = the caller's
//    upper bits when obj is null, the compare result otherwise). A reimplementation entering them with another EAX fails on the log or on the result.
// 0x00619070 is a __cdecl mock (two pointer arguments logged), 0x005B2020 a __fastcall mock (ECX = name, EDX = pattern, no stack args), both returning zero about half of the time.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/player/ZHITMAN2_vf280.cpp"

namespace {
uint8_t* g_ci[3] = {nullptr, nullptr, nullptr};

void ScrambleNames() {                                                               // the callees may change the class info's name pointer
    const uint32_t k = lab::ret32();
    if (k & 1) lab::put32(g_ci[(k >> 1) % 3], 4, (k & 0x10) ? 0u : lab::ret32());
}
uint32_t __fastcall M518130(void* self, void*, uint32_t name) {
    lab::rec(0x00518130, self, name);
    ScrambleNames();
    const uint32_t r = lab::ret32();
    const uint32_t z = lab::ret32();
    return r & ((z & 1) ? 0xFFFFFFFFu : 0xFFFFFF00u);                                // AL zero in about half of the cases, the upper bits random
}
uint32_t __cdecl M619070(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall M5B2020(uint32_t ecxv, uint32_t edxv) {
    lab::rec(0x005B2020, nullptr, ecxv, edxv);
    ScrambleNames();
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __cdecl H177(void* self, uint32_t eaxIn) {
    lab::rec(177, self, eaxIn);
    const uint32_t k = lab::ret32();
    if (k & 1) return eaxIn;                                                         // bare `ret` implementation: EAX untouched (= the vtable pointer the caller loaded)
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(lab::retPtr()));
}
__declspec(naked) void M177() {                                                      // __thiscall, no stack arguments
    __asm {
        push eax
        push ecx
        call H177
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H482EE0(void* ecxv, uint32_t eaxIn, uint32_t a1) {
    lab::rec(0x00482EE0, ecxv, a1, eaxIn);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                // null-argument path: only AL written
    return lab::ret32();
}
__declspec(naked) void M482EE0() {                                                   // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H482EE0
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00517FF0, 274, ZHITMAN2_vf280) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x00517FF0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(177, (void*)&M177);                                                       // class info of the object (naked: may return the EAX it got)
    vt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);                           // AL = 0/1, upper bits random
    vt.set(271, (void*)&lab::MockU32<271, uint32_t, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x00518130, (void*)&M518130);
    cm.mock(0x00619070, (void*)&M619070);
    cm.mock(0x005177D0, (void*)&lab::MockU32<0x005177D0, uint32_t>::fn);
    cm.mock(0x00482EE0, (void*)&M482EE0);
    cm.mock(0x005B2020, (void*)&M5B2020);
    cm.mock(0x0051C190, (void*)&lab::MockU32<0x0051C190, void*>::fn);
    cm.sites({0x00518030, 0x0051804F, 0x0051805E, 0x00518086, 0x005180C1, 0x005180CD, 0x005180EA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1300], obj[0x40], ci0[0x20], ci1[0x20], ci2[0x20];
    g_ci[0] = ci0; g_ci[1] = ci1; g_ci[2] = ci2;
    lab::g_retPtrs = {ci0, ci1, ci2};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(ci0, sizeof ci0);
    sc.add(ci1, sizeof ci1);
    sc.add(ci2, sizeof ci2);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, ci0, sizeof ci0);
        lab::fill(c.rng, ci1, sizeof ci1);
        lab::fill(c.rng, ci2, sizeof ci2);
        for (uint8_t* ci : {ci0, ci1, ci2}) if (c.rng.below(3) == 0) lab::put32(ci, 4, 0);       // null name -> the default string
        lab::putp(self, 0, vt.slot);
        lab::putp(obj, 0, vt.slot);
        if (c.rng.below(4) == 0) self[0x1143] = (uint8_t)(1 + c.rng.below(255)); else self[0x1143] = 0;
        void* const o = c.rng.below(6) == 0 ? nullptr : (void*)obj;
        const uint32_t k = c.rng.u32();                                              // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, o); }, [&] { return h2::impl::ZHITMAN2_vf280(self, k, o); });
    }
}
