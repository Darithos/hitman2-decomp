// Differential test: ZActor_vf082 (0x00464630) against the original code. Global fixture: g_pSysInterface (0x006A8C64) -> lab::SysIf; the "world" object at engine+0xAD8 is an own block whose
// vtable slot 158 returns one of two object blocks (slot 32 of those: 2 stack args = pointers to two vec3 locals of the original's stack frame, logged by VALUE after the slot-33 mock filled them).
//  * `this` vtable: slots 67 (4 args), 16, 34 (&this+0x57C; may overwrite that vec3 with special floats incl. signalling NaNs: the original reads V.y with FLD afterwards), 33 (two stack-vector
//    pointers: the mock fills both vec3 with special float patterns), 348, 345, 130 (arg = address of a global; zero about half of the time), 135 (2 args, EAX returned, full scripted EAX);
//  * direct mocks: 0x005BBFA0 (2 args), 0x00480700 (no args), 0x00424310 (GeomPtrToRef, 1 arg: only called when this->0x578 == 0); 0x005C1F30 (vec3 negate, ECX/EDX) is pure x87 and runs for REAL.
// Run at FNLAB_PC=24, 53 and 64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZActor_vf082.cpp"

namespace {
uint8_t* g_self = nullptr;

uint32_t __fastcall M34(void* self, void*, uint8_t* v) {
    lab::rec(34, self, (uint32_t)(uintptr_t)v);
    const uint32_t r = lab::ret32();
    if (r & 1) for (int k = 0; k < 3; ++k) lab::put32(v, k * 4, lab::specialF32(lab::g_env.ret));
    return lab::ret32();
}
uint32_t __fastcall M33(void* self, void*, uint8_t* l2, uint8_t* l) {
    lab::rec(33, self);                                                                    // the two vectors live on the stack: no pointers, contents defined only after the fill below
    for (int k = 0; k < 3; ++k) {
        lab::put32(l2, k * 4, lab::specialF32(lab::g_env.ret));
        lab::put32(l, k * 4, lab::specialF32(lab::g_env.ret));
    }
    return lab::ret32();
}
uint32_t __fastcall M32(void* self, void*, uint8_t* l2, uint8_t* l) {
    lab::rec(32, self);
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(lab::get32(l2, k * 4));
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(lab::get32(l, k * 4));
    return lab::ret32();
}
}

LAB_TEST(0x00464630, 317, ZActor_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00464630;
    lab::MockVT selfVt, worldVt, objVt;
    selfVt.set(67, (void*)&lab::MockU32<67, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    selfVt.set(16, (void*)&lab::MockU32<16, uint32_t>::fn);
    selfVt.set(34, (void*)&M34);
    selfVt.set(33, (void*)&M33);
    selfVt.set(348, (void*)&lab::MockU32<348>::fn);
    selfVt.set(345, (void*)&lab::MockU32<345, uint32_t>::fn);
    selfVt.set(130, (void*)&lab::MockZ<130, uint32_t>::fn);
    selfVt.set(135, (void*)&lab::MockU32<135, uint32_t, uint32_t>::fn);
    worldVt.set(158, (void*)&lab::MockPtr<158, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    objVt.set(32, (void*)&M32);
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.mock(0x00480700, (void*)&lab::MockU32<0x00480700>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00464647, 0x00464660, 0x00464726});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x700];
    alignas(16) uint8_t world[0x40];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    g_self = self;
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(objA);
    lab::g_retPtrs.push_back(objB);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(world, sizeof world);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, world, sizeof world);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(world, 0, worldVt.slot);
        lab::putp(objA, 0, objVt.slot);
        lab::putp(objB, 0, objVt.slot);
        lab::putp(sys.engine, 0xAD8, world);
        if (c.rng.coin()) lab::put32(self, 0x578, 0);                                    // the creation path
        lab::put32(self, 0x580, lab::specialF32(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActor_vf082(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
