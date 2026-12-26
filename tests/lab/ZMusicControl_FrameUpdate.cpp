// Differential test: ZMusicControl_FrameUpdate (0x004AA170). __thiscall, no stack argument, plain RET. Reads g_pSysInterface (0x006A8C64, pointer fixture lab::SysIf) and [sys+0x38], compares it with
// the UNALIGNED dword at this+0x1F1 (signed difference <= 0x400, boundaries and the signed-overflow case driven), copies it over, and calls virtual slot 34 (+0x88, no argument) and slot 36 (+0x90, one
// argument, RET 4) of its own vtable (0x0064D938). Both mocks are NAKED pass-throughs that log the entry EAX and return it unchanged / with AL replaced / random (and slot 34 sometimes 0), so a missing
// EAX preload fails. EAX = &sys[0x38] on the early path, 0, or the slot-36 result in full. The p == &sys[0x38] alias is dead code (the first compare then sees 0); not driven.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZMusicControl_FrameUpdate.cpp"

namespace {
uint32_t snc_mc_res(uint32_t eaxIn, bool allowZero) {
    const uint32_t k = lab::ret32() % (allowZero ? 4 : 3);
    switch (k) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() | 1u;
        default: return 0;
    }
}
uint32_t __cdecl snc_mc_H34(uint32_t eaxIn, void* ecxIn) { lab::rec(34, ecxIn, eaxIn); return snc_mc_res(eaxIn, true); }
uint32_t __cdecl snc_mc_H36(uint32_t eaxIn, void* ecxIn, uint32_t a) { lab::rec(36, ecxIn, eaxIn, a); return snc_mc_res(eaxIn, false); }
__declspec(naked) void snc_mc_M34() { __asm { push ecx
                                              push eax
                                              call snc_mc_H34
                                              add  esp, 8
                                              ret } }
__declspec(naked) void snc_mc_M36() { __asm { push dword ptr [esp + 4]
                                              push ecx
                                              push eax
                                              call snc_mc_H36
                                              add  esp, 12
                                              ret  4 } }
} // namespace

LAB_TEST(0x004AA170, 72, ZMusicControl_FrameUpdate) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004AA170;
    alignas(16) uint8_t self[0x300];
    lab::MockVT vt;
    vt.set(34, (void*)&snc_mc_M34);                           // vtable 0x0064D938 slot 34 (+0x88): no stack argument
    vt.set(36, (void*)&snc_mc_M36);                           // slot 36 (+0x90): one stack argument (RET 4)
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);

    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        uint32_t t, cur;
        std::memcpy(&t, sys.blk + 0x38, 4);
        const uint32_t k = c.rng.below(10);
        switch (k) {                                          // cur = t - delta
            case 0: cur = t - 0x400u; break;                  // difference == 0x400: not greater -> early
            case 1: cur = t - 0x401u; break;                  // 0x401: refresh
            case 2: cur = t - 0x3FFu; break;
            case 3: cur = t; break;
            case 4: cur = t + 5u; break;                      // negative difference
            case 5: t = 0x7FFFFFFFu; std::memcpy(sys.blk + 0x38, &t, 4); cur = 0xFFFFFFFFu; break;   // t - cur = 0x80000000: signed overflow -> negative -> early
            case 6: t = 0x80000000u; std::memcpy(sys.blk + 0x38, &t, 4); cur = 1u; break;            // 0x7FFFFFFF: positive -> refresh
            default: cur = t - 0x401u - (c.rng.u32() & 0xFFFFu); break;
        }
        std::memcpy(self + 0x1F1, &cur, 4);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self); },
                  [&] { return h2::impl::ZMusicControl_FrameUpdate(self, nullptr); });
    }
}
