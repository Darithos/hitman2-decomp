// Differential test: ZSHAPE_GetVertices (0x0044F730) against the original code. Global fixture: g_pSysInterface (0x006A8C64) via the standard sysif block: +0x18A0 holds a manager block whose +0x18 holds the
// receiver object; the receiver's vtable slot 53 (+0xD4) is a NAKED mock (one stack argument, RET 4) that logs ECX, its entry EAX and the argument (= [ [this+8] + 0x68 ]) and returns
// its entry EAX unchanged / with only AL replaced / a random value, like a real callee may (a missing EAX preload in the reimplementation shows up in the call log and in the compared full EAX).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZSHAPE_GetVertices.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M53() {               // __thiscall slot, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 53
        call H1
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x0044F730, 31, ZSHAPE_GetVertices) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044F730;
    lab::MockVT ovt;
    ovt.set(53, (void*)&M53);
    alignas(16) uint8_t self[0x40], blk[0x80], mgr[0x40], obj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    sc.add(mgr, sizeof mgr);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(self, 0x8, blk);
        lab::putp(sys.blk, 0x18A0, mgr);
        lab::putp(mgr, 0x18, obj);
        lab::putp(obj, 0, ovt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSHAPE_GetVertices(self, nullptr); });
    }
}
