// Differential test: FUN_004174c0 (0x004174C0, __thiscall(a), RET 4). Virtual slots 51 (a), 9 (0) and 53 (1) of `this` (vtable 0x0063BEC0 targets, each RET 4) are NAKED pass-through mocks that log
// their entry EAX (so a missing preload shows up) and return the entry EAX / an AL-patched value / a random value; slot 9 and slot 53 return AL = 0 about half of the time, [this+0x1FAE] is
// 0 about half of the time, so the loop runs 0..n passes and leaves through both exits. The direct callee 0x0041A620 (thiscall, no stack args, plain RET, site 0x004174FC) is a NAKED
// pass-through mock that logs ECX and its entry EAX. Full EAX compared (it is the mock's result).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004174c0.cpp"

namespace {
uint32_t Res(uint32_t eaxIn, bool alZeroSometimes) {
    uint32_t r;
    switch (lab::ret32() % 3) {
        case 0: r = eaxIn; break;
        case 1: r = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: r = lab::ret32(); break;
    }
    if (alZeroSometimes && (lab::ret32() & 1)) r &= 0xFFFFFF00u;
    return r;
}
uint32_t __cdecl H51(uint32_t eaxIn, void* self, uint32_t a) { lab::rec(51, self, a, eaxIn); return Res(eaxIn, false); }
uint32_t __cdecl H9(uint32_t eaxIn, void* self, uint32_t a) { lab::rec(9, self, a, eaxIn); return Res(eaxIn, true); }
uint32_t __cdecl H53(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(53, self, a, eaxIn);
    static_cast<uint8_t*>(self)[0x1FAE] = (lab::ret32() & 1) ? 0 : static_cast<uint8_t>(1 + (lab::ret32() & 0x7F));      // the pump clears the flag byte about half of the time (else the loop never ends)
    return Res(eaxIn, true);
}
uint32_t __cdecl HA620(uint32_t eaxIn, void* self) { lab::rec(0x0041A620, self, eaxIn); return Res(eaxIn, false); }
__declspec(naked) void M51() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       call H51
                                       add  esp, 12
                                       ret  4 } }
__declspec(naked) void M9() { __asm { push dword ptr [esp + 4]
                                      push ecx
                                      push eax
                                      call H9
                                      add  esp, 12
                                      ret  4 } }
__declspec(naked) void M53() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       call H53
                                       add  esp, 12
                                       ret  4 } }
__declspec(naked) void MA620() { __asm { push ecx
                                         push eax
                                         call HA620
                                         add  esp, 8
                                         ret } }
} // namespace

LAB_TEST(0x004174C0, 69, FUN_004174c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004174C0;
    lab::g_env.log.reserve(1 << 16);                                          // no heap growth (a syscall) while the original is being traced
    lab::CallMocks cm;
    cm.mock(0x0041A620, (void*)&MA620);
    cm.sites({0x004174FC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(51, (void*)&M51);
    vt.set(9, (void*)&M9);
    vt.set(53, (void*)&M53);
    alignas(16) static uint8_t self[0x2000];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(2)) self[0x1FAE] = 0;
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_004174c0(self, nullptr, a); });
    }
}
