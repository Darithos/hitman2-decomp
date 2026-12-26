// Differential test: FUN_0051c240 (0x0051C240, __thiscall(m), RET 4) against the original code. Global 0x006A8C64 -> a system block whose [+0x98] points at an "engine db" block; 0x00422270 (`lea eax,[ecx+0x1C4B]`)
// runs for real and yields the embedded object edb+0x1C4B, whose vtable pointer (put there unaligned) has slot 34 (+0x88, 2 args: name, &out) as a mock that logs the name and writes a scripted dword through `out`.
// Mocked at their call sites: 0x00424330 (GeomRefToPtr, thiscall 1 arg), 0x005287B0 (thiscall, 0 args, full random EAX: only AL is used), 0x0051C410 (thiscall 1 arg), 0x00563760 (thiscall 1 arg: a NAKED pass-through that
// logs ECX / the argument / its entry EAX and returns its entry EAX, AL-patched or random: callee-EAX rule, the original enters it with the previous call's EAX). `out` is returned by 0x00424330 and used as the receiver
// of 0x00563760, so it is one of two mock blocks (logged by identity). m is driven over 0..6 and big values (jump table 0..4 and the default), with the flag getter's AL 0 / non-zero.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0051c240.cpp"

namespace {
alignas(16) uint8_t T51_this[0x1200], T51_sys[0x100], T51_edb[0x2000], T51_obj0[0x20], T51_obj1[0x20];
uint32_t T51_pick = 0;
uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uint32_t __fastcall T51_V34(void* self, void*, uint32_t name, uint32_t outp) {
    lab::rec(34u, self, name);
    *reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(outp)) = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall T51_Geom(void* self, void*, uint32_t a) { lab::rec(0x00424330u, self, a); return P(T51_pick ? T51_obj1 : T51_obj0); }
uint32_t __fastcall T51_Flag(void* self, void*) {
    lab::rec(0x005287B0u, self);
    const uint32_t r = lab::ret32();
    return (r & 3u) == 0u ? (r & 0xFFFFFF00u) : r | 1u;
}
uint32_t __fastcall T51_410(void* self, void*, uint32_t a) { lab::rec(0x0051C410u, self, a); return lab::ret32(); }
uint32_t __cdecl T51_H(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(0x00563760u, ecxIn, a);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) { case 0: return eaxIn; case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); default: return lab::ret32(); }
}
__declspec(naked) void T51_M() { __asm { push dword ptr [esp + 4]
                                         push ecx
                                         push eax
                                         call T51_H
                                         add  esp, 12
                                         ret  4 } }
} // namespace

LAB_TEST(0x0051C240, 263, FUN_0051c240) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0051C240;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&T51_Geom);
    cm.mock(0x005287B0, (void*)&T51_Flag);
    cm.mock(0x0051C410, (void*)&T51_410);
    cm.mock(0x00563760, (void*)&T51_M);
    cm.sites({0x0051C28A, 0x0051C299, 0x0051C2B4, 0x0051C2CE, 0x0051C2DE, 0x0051C2F8, 0x0051C308, 0x0051C322, 0x0051C331, 0x0051C33B});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT ovt;
    ovt.set(34, (void*)&T51_V34);
    lab::Scene sc;
    sc.add(T51_this, sizeof T51_this);
    sc.add(T51_sys, sizeof T51_sys);
    sc.add(T51_edb, sizeof T51_edb);
    sc.add(T51_obj0, sizeof T51_obj0);
    sc.add(T51_obj1, sizeof T51_obj1);
    sc.globalPtr(0x006A8C64, T51_sys, 0);
    static const uint32_t ms[] = {0, 1, 2, 3, 4, 5, 6, 0x80000000u, 0xFFFFFFFFu, 100};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, T51_this, sizeof T51_this);
        lab::fill(c.rng, T51_sys, sizeof T51_sys);
        lab::fill(c.rng, T51_edb, 0x100);
        std::memset(T51_edb + 0x100, 0, sizeof T51_edb - 0x100);
        lab::fill(c.rng, T51_obj0, sizeof T51_obj0);
        lab::fill(c.rng, T51_obj1, sizeof T51_obj1);
        sc.globalPtr(0x006A8C64, T51_sys, 0);
        lab::putp(T51_sys, 0x98, T51_edb);
        lab::putp(T51_edb, 0x1C4B, ovt.slot);
        T51_pick = c.rng.below(2);
        const uint32_t m = ms[c.rng.below(sizeof ms / sizeof ms[0])];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(T51_this, m); }, [&] { return h2::impl::FUN_0051c240(T51_this, nullptr, m); });
    }
}
