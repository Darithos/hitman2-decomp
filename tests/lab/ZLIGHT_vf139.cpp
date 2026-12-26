// Differential test: ZLIGHT_vf139 (0x00442DC0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface). Two complete system-interface chains exist (blk1 = lab::SysIf's block,
// blk2 = a second block): blk -> +0x18A0 = block X -> +0x18 = object Y (mock vtable: slot 6 (RET 4, arg v) and slot 17 (RET 8, args v and 0) are naked EAX pass-throughs that sometimes return
// without writing EAX / only AL, so the full EAX proves the preload of ECX/EAX/EDX like the original; AL is zero about half of the time so both branches are driven).
// The slot-6 mock also (1/4 each) switches this+8 to the other light object and switches the GLOBAL 0x006A8C64 to the other chain (through Scene::setG): the original reads the global
// and every field again after the first call, and so must we. The direct call 0x005BAA20 (__thiscall, 1 arg) is mocked.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLIGHT_vf139.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_objs[2] = {nullptr, nullptr};
uint8_t* g_blks[2] = {nullptr, nullptr};
lab::Scene* g_sc = nullptr;
uint32_t PickR(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX: the original's EAX = v (its AL may be 0 or not)
        case 1: return (eaxIn & 0xFFFFFF00u) | ((r & 0x100) ? 0u : (lab::ret32() | 1u) & 0xFFu);   // only AL written (zero half of the time)
        case 2: return lab::ret32() & ((r & 0x100) ? 0xFFFFFF00u : 0xFFFFFFFFu);                    // full EAX written, AL zero half of the time
        default: return lab::ret32();
    }
}
uint32_t __cdecl HV6(void* ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t arg) {
    lab::rec(6, ecxv, arg, edxIn);
    const uint32_t m = lab::ret32();
    if ((m & 3) == 0) lab::putp(g_self, 8, g_objs[(m >> 2) & 1]);
    if (((m >> 4) & 3) == 0) g_sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_blks[(m >> 6) & 1]);
    return PickR(eaxIn);
}
uint32_t __cdecl HV17(void* ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2) {
    lab::rec(17, ecxv, a1, a2, edxIn);
    return PickR(eaxIn);
}
__declspec(naked) void MV6() {                                                 // __thiscall(ecx, 1 stack arg), RET 4: HV6(ecx, eax, edx, arg)
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call HV6
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void MV17() {                                                // __thiscall(ecx, 2 stack args), RET 8: HV17(ecx, eax, edx, a1, a2)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push edx
        push eax
        push ecx
        call HV17
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x00442DC0, 73, ZLIGHT_vf139) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00442DC0;
    lab::CallMocks cm;
    cm.mock(0x005BAA20, (void*)&lab::MockU32<0x005BAA20, uint32_t>::fn);        // __thiscall, 1 stack arg, full EAX
    cm.sites({0x00442E02});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t objA[0x80], objB[0x80];
    alignas(16) uint8_t x1[0x40], x2[0x40], y1[0x40], y2[0x40];
    alignas(16) uint8_t blk2[0x2000];
    g_self = self;
    g_objs[0] = objA;
    g_objs[1] = objB;
    lab::MockVT vtY;
    vtY.set(6, (void*)&MV6);
    vtY.set(17, (void*)&MV17);
    lab::SysIf sys;
    g_blks[0] = sys.blk;
    g_blks[1] = blk2;
    lab::Scene sc;
    g_sc = &sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(x1, sizeof x1);
    sc.add(x2, sizeof x2);
    sc.add(y1, sizeof y1);
    sc.add(y2, sizeof y2);
    sc.add(blk2, sizeof blk2);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, x1, sizeof x1);
        lab::fill(c.rng, x2, sizeof x2);
        lab::fill(c.rng, y1, sizeof y1);
        lab::fill(c.rng, y2, sizeof y2);
        lab::fill(c.rng, blk2, sizeof blk2);
        sys.fill(c.rng);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);          // a previous case may have left the other chain in the global
        lab::putp(sys.blk, 0x18A0, x1);
        lab::putp(blk2, 0x18A0, x2);
        lab::putp(x1, 0x18, y1);
        lab::putp(x2, 0x18, y2);
        lab::putp(y1, 0, vtY.slot);
        lab::putp(y2, 0, vtY.slot);
        lab::putp(self, 8, g_objs[c.rng.u32() & 1]);
        // v = obj+0x68: the low byte is zero sometimes, so that a pass-through of the entry EAX gives AL == 0 too
        lab::put32(objA, 0x68, c.rng.below(3) == 0 ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32());
        lab::put32(objB, 0x68, c.rng.below(3) == 0 ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLIGHT_vf139(self, nullptr); });
    }
    g_sc = nullptr;
}
