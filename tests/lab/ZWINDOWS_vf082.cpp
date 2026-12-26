// Differential test: ZWINDOWS_vf082 (0x004BD070) against the original code. Lab v2 + global fixture lab::SysIf (0x006A8C64) + x87 (an FLD/FSTP float round trip: signalling NaNs come out quiet).
//  * direct calls 0x004BCF80 / 0x004B9040 (__thiscall, no args), 0x00424310 (GeomPtrToRef, 1 arg) are mocked; 0x00424310 sometimes (a) swaps the vtable pointer of the child at this->0x68 (the original read it BEFORE
//    this call and calls slot 155 through that old table), (b) re-points this->0x68 at a second child (the original re-reads it for the receiver and later for the `|= 0x210000`), (c) re-points g_pSysInterface
//    at a second block (the original reads the global again before the system-interface vf26 call); the Scene is reset every case with globalPtr;
//  * this vtable: slot 62 (2 args), 190 (the float as 4 stack bytes, mock may change the flag byte of the helper object: the original reads it AFTER that call), 188 (the byte, zero-extended): full scripted EAX;
//  * the child's vtable: slot 155 (1 arg); the system interface's vf26 returns the helper object (float at +0xE4: special bit patterns incl. SNaN, byte at +0xF8) from the mock table of sys / sys2.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf082.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_childB = nullptr;
uint8_t* g_helperObj = nullptr;
lab::Scene* g_sc = nullptr;
lab::SysIf* g_sys2 = nullptr;
void* g_altChildVt = nullptr;

uint32_t __fastcall M424310(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00424310, ecxv, a);
    const uint32_t r = lab::ret32();
    if ((r & 7u) == 0u) lab::putp(lab::get32(g_self, 0x68) ? reinterpret_cast<void*>(static_cast<uintptr_t>(lab::get32(g_self, 0x68))) : nullptr, 0, g_altChildVt);
    if ((r & 0x38u) == 0u) lab::putp(g_self, 0x68, g_childB);
    if ((r & 0x1C0u) == 0u) g_sc->setG<uint32_t>(0x006A8C64, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_sys2->blk)));
    return lab::ret32();
}
uint32_t __fastcall M190(void* self, void*, uint32_t a) {
    lab::rec(190, self, a);
    const uint32_t r = lab::ret32();
    if ((r & 3u) == 0u) g_helperObj[0xF8] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BD070, 138, ZWINDOWS_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004BD070;
    lab::MockVT selfVt, childVt, altChildVt;
    selfVt.set(62, (void*)&lab::MockU32<62, uint32_t, uint32_t>::fn);
    selfVt.set(190, (void*)&M190);
    selfVt.set(188, (void*)&lab::MockU32<188, uint32_t>::fn);
    childVt.set(155, (void*)&lab::MockU32<155, uint32_t>::fn);
    altChildVt.set(155, (void*)&lab::MockU32<9155, uint32_t>::fn);
    g_altChildVt = altChildVt.slot;
    lab::CallMocks cm;
    cm.mock(0x004BCF80, (void*)&lab::MockU32<0x004BCF80>::fn);
    cm.mock(0x004B9040, (void*)&lab::MockU32<0x004B9040>::fn);
    cm.mock(0x00424310, (void*)&M424310);
    cm.sites({0x004BD074, 0x004BD07B, 0x004BD0A3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t childA[0x80];
    alignas(16) uint8_t childB[0x80];
    alignas(16) uint8_t helperObj[0x100];
    g_self = self;
    g_childB = childB;
    g_helperObj = helperObj;
    lab::SysIf sys, sys2;
    g_sys2 = &sys2;
    lab::g_retPtrs = {helperObj};
    sys.vt.set(26, (void*)&lab::MockPtr<26>::fn);
    sys2.vt.set(26, (void*)&lab::MockPtr<9026>::fn);
    lab::Scene sc;
    g_sc = &sc;
    sc.add(self, sizeof self);
    sc.add(childA, sizeof childA);
    sc.add(childB, sizeof childB);
    sc.add(helperObj, sizeof helperObj);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, childA, sizeof childA);
        lab::fill(c.rng, childB, sizeof childB);
        lab::fill(c.rng, helperObj, sizeof helperObj);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                                          // undo a re-pointing of the previous case
        lab::putp(self, 0, selfVt.slot);
        lab::putp(self, 0x68, childA);
        lab::putp(childA, 0, childVt.slot);
        lab::putp(childB, 0, childVt.slot);
        lab::put32(helperObj, 0xE4, lab::specialF32(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINDOWS_vf082(self, nullptr); });
    }
    lab::g_retPtrs.clear();
    g_sc = nullptr;
}
