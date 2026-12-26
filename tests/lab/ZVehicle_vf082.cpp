// Differential test: ZVehicle_vf082 (0x00595440) against the original code. Lab v2 + global fixture lab::SysIf (0x006A8C64; its +0x189C holds the object whose vf24 is called) + x87 (fld/fadd/fstp m32).
//  * 0x00592600 (base init) and 0x005BCC30 (copies a vec3 to the destination pointer, RET 4, EAX = the destination in the real one) are mocked: logs ECX / the argument; the 0x005BCC30 mock writes
//    three special floats (zeros, 1, huge, denormal, NaNs ...) into the destination (this+0x1A8 / +0x1B4: the following fadd/fstp results are compared bit for bit) and returns scripted full EAX;
//  * the object at g->0x189C is null one time in five (the function then returns the second 0x005BCC30 result: no further call); otherwise vf24 (two stack args: the unaligned dword at this+0xEA and the
//    string id) logs the receiver, so the SECOND call, which re-reads g and g->0x189C without a null test, is checked: the first vf24 call sometimes (a) changes g->0x189C to another object, (b) re-points
//    g_pSysInterface at a second block (the Scene is reset every case with globalPtr);
//  * this->0x8 (the vec3 source object) is a mock block; the unaligned stores at this+0x25E / +0x262 are compared in the post-state. Run at FNLAB_PC=24/53/64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZVehicle_vf082.cpp"

namespace {
lab::Scene* g_sc = nullptr;
lab::SysIf* g_sys = nullptr;
lab::SysIf* g_sys2 = nullptr;
uint8_t* g_objC = nullptr;

uint32_t __fastcall M5BCC30(void* ecxv, void*, uint32_t dest) {
    lab::rec(0x005BCC30, ecxv, dest);
    uint8_t* d = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(dest));
    lab::put32(d, 0, lab::specialF32(lab::g_env.ret));
    lab::put32(d, 4, lab::specialF32(lab::g_env.ret));
    lab::put32(d, 8, lab::specialF32(lab::g_env.ret));
    const uint32_t r = lab::ret32();
    return (r & 1u) ? dest : lab::ret32();
}
uint32_t __fastcall V24(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(24, self, a, b);
    const uint32_t r = lab::ret32();
    if ((r & 3u) == 0u) lab::putp(g_sys->blk, 0x189C, g_objC);
    if ((r & 0x18u) == 0u) g_sc->setG<uint32_t>(0x006A8C64, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_sys2->blk)));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00595440, 162, ZVehicle_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00595440;
    lab::MockVT objVt;
    objVt.set(24, (void*)&V24);
    lab::CallMocks cm;
    cm.mock(0x00592600, (void*)&lab::MockU32<0x00592600>::fn);
    cm.mock(0x005BCC30, (void*)&M5BCC30);
    cm.sites({0x00595444, 0x00595453, 0x00595462});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t src[0x80];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objC[0x40];
    alignas(16) uint8_t objD[0x40];
    g_objC = objC;
    lab::SysIf sys, sys2;
    g_sys = &sys;
    g_sys2 = &sys2;
    lab::Scene sc;
    g_sc = &sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    sc.add(objA, sizeof objA);
    sc.add(objC, sizeof objC);
    sc.add(objD, sizeof objD);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objC, sizeof objC);
        lab::fill(c.rng, objD, sizeof objD);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                                          // undo a re-pointing of the previous case
        lab::putp(self, 8, src);
        lab::putp(objA, 0, objVt.slot);
        lab::putp(objC, 0, objVt.slot);
        lab::putp(objD, 0, objVt.slot);
        lab::putp(sys.blk, 0x189C, c.rng.below(5) == 0 ? nullptr : static_cast<void*>(objA));
        lab::putp(sys2.blk, 0x189C, objD);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZVehicle_vf082(self, nullptr); });
    }
    g_sc = nullptr;
}
