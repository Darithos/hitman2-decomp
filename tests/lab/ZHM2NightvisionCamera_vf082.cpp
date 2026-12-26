// Differential test: ZHM2NightvisionCamera_vf082 (0x004EEF90) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) read TWICE by the original; the mock of 0x00422270
// (returns a mock object P with a vtable) re-points the global at a second block through Scene::setG sometimes, so reading the pointer once (or the helper object once) fails the test. 0x00424300 is
// mocked (full EAX). P's slot 24 (RET 12: name global address 0x0068C154, the 0x00424300 result, 0x10) is a naked EAX pass-through that returns its entry EAX (= the 0x00424300 result) unchanged /
// only AL written / 0 / a random EAX, so the full EAX proves the preload of ECX/EAX like the original.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2NightvisionCamera_vf082.cpp"

namespace {
lab::Scene* g_sc = nullptr;
uint8_t* g_blk2 = nullptr;
// 0x00422270: __thiscall, no stack args: logs ECX, sometimes switches the global, returns an object P
uint32_t __fastcall M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0 && g_sc && g_blk2) g_sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_blk2);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
uint32_t __cdecl HV24(void* ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(24, ecxv, a1, a2, a3);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        case 2: return 0u;
        default: return lab::ret32();
    }
}
__declspec(naked) void MV24() {                                                // __thiscall(ecx, 3 stack args), RET 12: HV24(ecx, eax, a1, a2, a3)
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call HV24
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x004EEF90, 61, ZHM2NightvisionCamera_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EEF90;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);        // __thiscall, 1 stack arg, full EAX
    cm.sites({0x004EEFA1, 0x004EEFB9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t objP0[0x40], objP1[0x40];
    alignas(16) uint8_t blk2[0x200], eng2[0x200];
    lab::MockVT vtP;
    vtP.set(24, (void*)&MV24);
    lab::g_retPtrs = {objP0, objP1};
    lab::SysIf sys;
    lab::Scene sc;
    g_sc = &sc; g_blk2 = blk2;
    sc.add(self, sizeof self);
    sc.add(objP0, sizeof objP0); sc.add(objP1, sizeof objP1);
    sc.add(blk2, sizeof blk2); sc.add(eng2, sizeof eng2);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objP0, sizeof objP0); lab::fill(c.rng, objP1, sizeof objP1);
        lab::fill(c.rng, blk2, sizeof blk2); lab::fill(c.rng, eng2, sizeof eng2);
        sys.fill(c.rng);
        lab::putp(objP0, 0, vtP.slot); lab::putp(objP1, 0, vtP.slot);
        lab::putp(blk2, 0x98, eng2);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                                   // (re)point the global at the first block each iteration
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2NightvisionCamera_vf082(self, nullptr); });
    }
    g_sc = nullptr; g_blk2 = nullptr;
}
