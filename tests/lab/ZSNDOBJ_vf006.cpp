// Differential test: ZSNDOBJ_vf006 (0x00454C80) against the original code. Global fixture: g_pSysInterface (sysif.h; +0x98 = the engine object, ECX of the mocked 0x004242C0).
// Mocked direct calls: 0x0043BC30 (RET 4; AL zero about a third of the time, random upper bits, so the early return's full EAX is compared), 0x0042BDE0 (stream >> int*: writes 4 random bytes
// through the pointer it is handed, i.e. into this+0x1C: the later read of this+0x1C must see them), 0x0042BE20 (stream >> bool*: writes 1 byte into this+0x20) and 0x004242C0 (RET 4; random
// full EAX, which is stored into this+0x18 and returned with AL forced to 1).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSNDOBJ_vf006.cpp"

namespace {
uint32_t __fastcall M43BC30(void* self, void*, void* stream) {
    lab::rec(0x43BC30, self, stream);
    const uint32_t r = lab::ret32();
    const uint32_t v = lab::ret32();
    return (r % 3 == 0) ? (v & 0xFFFFFF00u) : v | 1u;
}
uint32_t __fastcall M42BDE0(void* self, void*, uint32_t* p) {
    lab::rec(0x42BDE0, self, p);
    *p = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M42BE20(void* self, void*, uint8_t* p) {
    lab::rec(0x42BE20, self, p);
    *p = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00454C80, 77, ZSNDOBJ_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                            // EAX = r1 (AL = 0) or (r & 0xFFFFFF00) | 1
    const Fn original = (Fn)0x00454C80;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&M43BC30);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x0042BE20, (void*)&M42BE20);
    cm.mock(0x004242C0, (void*)&lab::MockU32<0x004242C0, uint32_t>::fn);
    cm.sites({0x00454C89, 0x00454C9E, 0x00454CA9, 0x00454CBD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSNDOBJ_vf006(self, nullptr, stream); });
    }
}
