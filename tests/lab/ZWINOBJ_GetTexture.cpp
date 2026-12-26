// Differential test: ZWINOBJ_GetTexture (0x004BADC0, __thiscall, RET 4, argument idx) against the original code. [this+0x3C] is the entry table (null in a quarter of the cases: EAX = 0 and no
// call). Otherwise mgr = [[g_pSysInterface(0x006A8C64) + 0x18A0] + 0x18] (the global holds a pointer: Scene.globalPtr; two further pointer loads inside the mock blocks) and
// tbl[idx] is passed to mgr's vtable slot 3 (+0xC, __thiscall, RET 4), mocked by a NAKED mock that logs ECX, its argument and its ENTRY EAX and returns either that entry EAX (the real
// callee can return without writing EAX: the reimplementation must preload EAX = the entry) or a pointer from g_retPtrs; the word at result+4 is then returned zero-extended (full EAX
// compared). All table entries and results point at valid mock blocks (page 0 cannot be mapped, so the result is never null).
#include "lab.h"
#include "../../src/ui/ZWINOBJ_GetTexture.cpp"

namespace {
uint32_t __cdecl HSlot3(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(3, self, a, eaxIn);
    return (lab::ret32() & 1) ? eaxIn : (uint32_t)(uintptr_t)lab::retPtr();
}
__declspec(naked) void MSlot3() {               // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HSlot3
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004BADC0, 49, ZWINOBJ_GetTexture) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BADC0;
    lab::MockVT vt;
    vt.set(3, (void*)&MSlot3);
    alignas(16) uint8_t self[0x80], tbl[0x40], sysif[0x2000], o1[0x40], mgr[0x40], objA[0x40], objB[0x40];
    lab::g_retPtrs = {objA, objB};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tbl, sizeof tbl);
    sc.add(o1, sizeof o1);
    sc.add(mgr, sizeof mgr);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.globalPtr(0x006A8C64, sysif, sizeof sysif);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tbl, sizeof tbl);
        lab::fill(c.rng, sysif, sizeof sysif);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(mgr, 0, vt.slot);
        lab::putp(o1, 0x18, mgr);
        lab::putp(sysif, 0x18A0, o1);
        for (int k = 0; k < 16; ++k) lab::putp(tbl, 4 * k, (c.rng.u32() & 1) ? (void*)objA : (void*)objB);
        if (i % 4 == 0) lab::put32(self, 0x3C, 0u);
        else lab::putp(self, 0x3C, tbl);
        const uint32_t idx = c.rng.below(16);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::ZWINOBJ_GetTexture(self, nullptr, idx); });
    }
    lab::g_retPtrs.clear();
}
