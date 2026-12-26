// Differential test: ZBoid_vf083 (0x004F57F0) against the original code. Global fixture: g_pSysInterface (0x006A8C64) -> lab::SysIf; the +0x189C pointer of the system interface is a
// mock object (vtable slot 32) or NULL (the original tests it); the +0x98 engine object is ECX of every 0x00424330 call.
//  * direct mocks: 0x0043E670 (base update, plain), 0x00424330 (GeomRefToPtr, __thiscall 1 arg; the FIRST call returns the geometry block G (it is dereferenced), later calls return
//    `this` (-> the index is stored), G, another block or 0);
//  * `this` vtable: slot 62 (2 args), slot 9 (returns the owner block); geometry list object (G+0x18): slot 5 (a small signed count, 0..4 or negative) and slot 12 (1 arg);
//    owner slot 33 (2 stack args = this+0x14F, this+0x137: logged as numbers; the mock fills both vec3 with special float patterns and sometimes changes this+0x105 (the scale argument,
//    which the original reads LAST)); the slot-32 mock sometimes changes this+0x11D (the geometry ref, which the original reads after that call);
//  * 0x005C1F10 (negate vec3) and 0x005C1F70 (scale vec3, returns `fnstsw ax` in AX with the upper EAX bits of its entry EAX = this+0x105) are pure x87 and run for REAL on both
//    sides: the return value is (this->0x105 & 0xFFFF0000) | x87 status word, so both sides start with fnclex. Run at FNLAB_PC=24, 53 and 64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBoid_vf083.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_geom = nullptr;
uint8_t* g_other = nullptr;
int g_n24330 = 0;

void clearFpu() { __asm fnclex }

uint32_t __fastcall M24330(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00424330, ecxv, a);
    if (g_n24330++ == 0) return (uint32_t)(uintptr_t)g_geom;
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return (uint32_t)(uintptr_t)g_self;
        case 1: return (uint32_t)(uintptr_t)g_other;
        case 2: return 0;
        default: return (uint32_t)(uintptr_t)g_geom;
    }
}
uint32_t __fastcall M5(void* self, void*) {                                                  // vf5: element count
    lab::rec(5, self);
    static const int32_t k[] = {0, 1, 2, 3, 4, 1, 2, -1, -5, 4};
    const uint32_t r = lab::ret32();
    return (uint32_t)k[r % (sizeof k / sizeof k[0])];
}
uint32_t __fastcall M32(void* self, void*, uint32_t a) {
    lab::rec(32, self, a);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(g_self, 0x11D, lab::ret32());                                       // the geometry ref is read after this call
    return lab::ret32();
}
uint32_t __fastcall M33(void* self, void*, uint8_t* b, uint8_t* a) {
    lab::rec(33, self, (uint32_t)(uintptr_t)b, (uint32_t)(uintptr_t)a);
    for (int k = 0; k < 3; ++k) {
        lab::put32(a, k * 4, lab::specialF32(lab::g_env.ret));
        lab::put32(b, k * 4, lab::specialF32(lab::g_env.ret));
    }
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(g_self, 0x105, lab::specialF32(lab::g_env.ret));                    // the scale argument is read at the very end
    return lab::ret32();
}
}

LAB_TEST(0x004F57F0, 322, ZBoid_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F57F0;
    lab::MockVT selfVt, obj189Vt, lstVt, ownerVt;
    selfVt.set(62, (void*)&lab::MockU32<62, uint32_t, uint32_t>::fn);
    selfVt.set(9, (void*)&lab::MockPtr<9>::fn);
    obj189Vt.set(32, (void*)&M32);
    lstVt.set(5, (void*)&M5);
    lstVt.set(12, (void*)&lab::MockU32<12, uint32_t>::fn);
    ownerVt.set(33, (void*)&M33);
    lab::CallMocks cm;
    cm.mock(0x0043E670, (void*)&lab::MockU32<0x0043E670>::fn);
    cm.mock(0x00424330, (void*)&M24330);
    cm.sites({0x004F57F5, 0x004F5834, 0x004F586C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x260];
    alignas(16) uint8_t geom[0x40];
    alignas(16) uint8_t lst[0x40];
    alignas(16) uint8_t other[0x40];
    alignas(16) uint8_t owner[0x40];
    alignas(16) uint8_t obj189[0x40];
    g_self = self;
    g_geom = geom;
    g_other = other;
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(owner);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sc.add(lst, sizeof lst);
    sc.add(other, sizeof other);
    sc.add(owner, sizeof owner);
    sc.add(obj189, sizeof obj189);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, lst, sizeof lst);
        lab::fill(c.rng, other, sizeof other);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, obj189, sizeof obj189);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(geom, 0x18, lst);
        lab::putp(lst, 0, lstVt.slot);
        lab::putp(owner, 0, ownerVt.slot);
        lab::putp(obj189, 0, obj189Vt.slot);
        lab::putp(sys.blk, 0x189C, c.rng.below(4) ? (void*)obj189 : nullptr);
        lab::put32(self, 0x105, lab::specialF32(c.rng));
        lab::Both(c, sc, c.rng.u32(),
                  [&] { clearFpu(); g_n24330 = 0; return original(self); },
                  [&] { clearFpu(); g_n24330 = 0; return h2::impl::ZBoid_vf083(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
