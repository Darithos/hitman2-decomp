// Differential test: ZItemTemplateWeapon_vf178 (0x00475560) against the original code (RET 4; EAX = (dtor result & ~0xFF) | 1).
// Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): only +0x98 (engine block, ECX of 0x00424330) is used.
// The original builds a 0x40D0-byte frame (the real __chkstk 0x005A1750 runs, it is not mocked): three out dwords L0/L1/L2 at +0/+4/+8 and the scratch object at +0xC. Stack addresses differ between the
// two runs, so every mock that receives one logs it RELATIVE to the first out pointer it saw in this run (L1 = +0, L0 = -4, L2 = +4, scratch = +8): that proves the layout of the frame exactly.
// Mocks: obj slot 34 (0x88, 2 stack args: name, &out; RET 8): writes the out dword (L0 is read back by the original and passed to 0x00424330); 0x00424330 (1 arg); 0x005B1260 (ctor) and 0x005B12D0 (dtor):
// __thiscall plain RET, scripted EAX (the dtor's result reaches EAX bits 8..31).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf178.cpp"

namespace {
uint32_t s_base = 0;
uint32_t relOf(const void* p) {
    const uint32_t a = (uint32_t)(uintptr_t)p;
    if (s_base == 0) s_base = a;
    return a - s_base;
}
uint32_t __fastcall M34(void* self, void*, const void* name, volatile uint32_t* out) {
    lab::rec(34, self, name, relOf(const_cast<uint32_t*>(out)));
    *out = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall MCtor(void* self, void*) {
    lab::rec(0x005B1260, nullptr, relOf(self));
    return lab::ret32();
}
uint32_t __fastcall MDtor(void* self, void*) {
    lab::rec(0x005B12D0, nullptr, relOf(self));
    return lab::ret32();
}
}

LAB_TEST(0x00475560, 130, ZItemTemplateWeapon_vf178) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00475560;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x005B1260, (void*)&MCtor);
    cm.mock(0x005B12D0, (void*)&MDtor);
    cm.sites({0x004755AB, 0x004755C8, 0x004755D1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT ovt;
    ovt.set(34, (void*)&M34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, ovt.slot);
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed,
                  [&] { s_base = 0; return original(self, obj); },
                  [&] { s_base = 0; return h2::impl::ZItemTemplateWeapon_vf178(self, nullptr, obj); });
    }
}
