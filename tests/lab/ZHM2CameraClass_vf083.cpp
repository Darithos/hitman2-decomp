// Differential test: ZHM2CameraClass_vf083 (0x004ED2B0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) read TWICE by the original (before 0x00422270 and again before
// 0x00424330): the virtual call's mock sometimes re-points the global at a second block through Scene::setG, so reading the pointer once fails the test. 0x0043E670, 0x00422270 (returns a mock object P,
// a pointer with a vtable) and 0x00424330 (full EAX, returned and stored at this+0x19A) are mocked. P's slot 34 (RET 8) logs the property name pointer (a global's ADDRESS, 0x00684EB4) and writes 4 scripted
// bytes through the out pointer (the original's 4-byte frame slot, compared by value, not by address) or leaves it untouched (the slot is zero-initialised).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2CameraClass_vf083.cpp"

namespace {
lab::Scene* g_sc = nullptr;
uint8_t* g_blk2 = nullptr;
uint32_t __fastcall Vf34(void* self, void*, const void* name, uint32_t* out) {
    lab::rec(34, self, name);                                                   // `out` is a stack address (differs between the two runs): compared by value below
    const uint32_t r = lab::ret32();
    if (r & 1) *out = lab::ret32();
    if ((r & 6) == 0 && g_sc && g_blk2) g_sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_blk2);   // the global changes between the two reads
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004ED2B0, 83, ZHM2CameraClass_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004ED2B0;
    lab::CallMocks cm;
    cm.mock(0x0043E670, (void*)&lab::MockU32<0x0043E670>::fn);                  // __thiscall, no stack args, result ignored
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);                  // __thiscall, no stack args, returns the object P
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);        // __thiscall, 1 stack arg, full EAX
    cm.sites({0x004ED2B4, 0x004ED2C4, 0x004ED2F5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t objP0[0x40], objP1[0x40];
    alignas(16) uint8_t blk2[0x200], eng2[0x200];
    lab::MockVT vtP;
    vtP.set(34, (void*)&Vf34);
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2CameraClass_vf083(self, nullptr); });
    }
    g_sc = nullptr; g_blk2 = nullptr;
}
