// Differential test: ZWindElement_Load (0x004B13E0, __thiscall, one argument, RET 4) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h), whose +0x98 holds
// the engine object, read AFTER the stream call. The stream operator>>(int*) 0x0042BDE0 (__thiscall, ECX = the stream, ONE stack argument = the address of a 4-byte slot, RET 4) is a custom
// mock: the original passes the address of its OWN stack argument slot (holding the stream pointer until the callee writes it), so the pointer is not logged (it differs between the two runs)
// but the value the slot holds on entry is (it must equal the stream pointer), then the mock stores a scripted dword into it (or, one case in five, leaves it untouched). GeomRefToPtr
// 0x00424330 (ECX = the engine object, ONE stack argument = the slot's value read back, RET 4, writes all of EAX) is MockU32. [this+0x72] / [this+0x76] and the flag dword at this+8 (bit 6
// cleared, the rest kept) are compared through the block. EAX = (GeomRefToPtr result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZWindElement_Load.cpp"

namespace {
uint32_t __fastcall MStreamIn(void* self, void*, uint32_t* p) {
    lab::rec(0x0042BDE0u, self, *p);
    const uint32_t r = lab::ret32();
    const uint32_t v = lab::ret32();
    if (v % 5 != 0) *p = lab::ret32();
    return r;
}
} // namespace

LAB_TEST(0x004B13E0, 64, ZWindElement_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B13E0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&MStreamIn);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004B13F5, 0x004B140B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWindElement_Load(self, nullptr, stream); });
    }
}
