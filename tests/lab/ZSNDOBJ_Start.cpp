// Differential test: ZSNDOBJ::Start (0x00454880) against the original code. __thiscall without stack arguments (plain RET); EAX = the owner / state pointer / engine pointer or the result of
// a vf127 / vf46 call (naked pass-through mocks: entry EAX unchanged / only AL replaced / random).
// Global fixture g_pSysInterface (lab::SysIf): [+0x189C] = an object with slot 18 (+0x48, 1 arg, AL = bool; null in a fifth of the cases), [+0x98] = the engine block whose byte [+0xB9B] is random.
// Fields: [this+8] owner (bit 10 of [+0x3C] set / clear), [this+0x18] state block ([+0x3C] with / without bit 1), [this+0x1C] argument, [this+0x20] byte written.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZSNDOBJ_Start.cpp"

namespace {
uint32_t Tsnd_pass(uint32_t e) {
    switch (lab::ret32() % 3) {
        case 0: return e;
        case 1: return (e & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl Tsnd_H127(uint32_t eaxIn, void* ecxIn, uint32_t a) { lab::rec(127u, ecxIn, a); lab::g_env.log.push_back(eaxIn); return Tsnd_pass(eaxIn); }
uint32_t __cdecl Tsnd_H46(uint32_t eaxIn, void* ecxIn, uint32_t a) { lab::rec(46u, ecxIn, a); lab::g_env.log.push_back(eaxIn); return Tsnd_pass(eaxIn); }
__declspec(naked) void Tsnd_M127() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call Tsnd_H127
                                            add  esp, 12
                                            ret  4 } }
__declspec(naked) void Tsnd_M46() { __asm { push dword ptr [esp + 4]
                                           push ecx
                                           push eax
                                           call Tsnd_H46
                                           add  esp, 12
                                           ret  4 } }
} // namespace

LAB_TEST(0x00454880, 206, ZSNDOBJ_Start) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00454880;
    alignas(16) static uint8_t self[0x40], owner[0x40], state[0x40], tobj[0x20];
    static lab::MockVT vt, tvt;
    vt.set(127, (void*)&Tsnd_M127);
    vt.set(46, (void*)&Tsnd_M46);
    tvt.set(18, (void*)&lab::MockBool<18, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(state, sizeof state);
    sc.add(tobj, sizeof tobj);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, state, sizeof state);
        lab::fill(c.rng, tobj, sizeof tobj);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 8, owner);
        lab::putp(self, 0x18, state);
        lab::putp(tobj, 0, tvt.slot);
        lab::putp(sys.blk, 0x189C, c.rng.below(5) == 0 ? nullptr : (void*)tobj);
        lab::put32(owner, 0x3C, (c.rng.u32() & ~0x400u) | (c.rng.below(3) == 0 ? 0x400u : 0u));
        if (c.rng.below(3) == 0) lab::put32(state, 0x3C, c.rng.below(2) ? 0u : 2u | (c.rng.u32() & ~2u));
        if (c.rng.below(3) == 0) sys.engine[0xB9B] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSNDOBJ_Start(self, nullptr); });
    }
}
