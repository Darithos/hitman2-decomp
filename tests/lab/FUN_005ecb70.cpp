// Differential test: FUN_005ecb70 (0x005ECB70, constructor of the sound class with vtable 0x00661730) against the original code. The base constructor 0x005F9830 (__thiscall, no stack
// argument, plain RET) is mocked at its call site 0x005ECB73: it logs ECX and, like the real one, WRITES several of the fields the function stores afterwards (+0x8061, +0x801D, +0xA269 ...:
// the later stores must win, so a reordered store shows in the post-state) and returns a random EAX (which the original overwrites). The whole block and the full EAX (= this) are compared.
// 0x006C7050 (stored at +0x801D) is only an address: no global is touched.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ecb70.cpp"

namespace {
uint32_t __fastcall MBase(void* self, void*) {
    lab::rec(0x005F9830, self);
    uint8_t* p = static_cast<uint8_t*>(self);
    lab::put32(p, 0x8061, lab::ret32());
    lab::put32(p, 0xA269, lab::ret32());
    lab::put32(p, 0x801D, lab::ret32());
    lab::put32(p, 0x8055, lab::ret32());
    lab::put32(p, 0x0000, lab::ret32());
    p[0xA26D] = (uint8_t)lab::ret32();
    p[0xA272] = (uint8_t)lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005ECB70, 64, FUN_005ecb70) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005ECB70;
    lab::CallMocks cm;
    cm.mock(0x005F9830, (void*)&MBase);
    cm.sites({0x005ECB73});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t self[0xA280];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        uint32_t* q = reinterpret_cast<uint32_t*>(self);
        for (size_t k = 0; k < sizeof self / 4; ++k) q[k] = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ecb70(self, nullptr); });
    }
}
