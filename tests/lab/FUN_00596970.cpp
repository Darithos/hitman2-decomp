// Differential test: FUN_00596970 (0x00596970). __thiscall, one stack argument (the load stream), RET 4. Mocked: 0x0042BEA0 (stream, pointer: the mock writes 3 scripted dwords there and logs the
// pointer) at 0x0059697E / 0x005969C6; 0x0042BDE0 (stream, pointer to an int: writes a scripted dword through it; the pointer is logged when it points into the object, and a stack address (the
// original's own argument slot, our local) is logged as a marker) at 0x00596996 / 0x005969A2 / 0x005969DC / 0x005969E7 / 0x005969F2; 0x0042BE20 (stream, pointer to a byte: writes one byte) at
// 0x005969D1; 0x00424320 (ECX = [g_pSysInterface+0x98], one value = the int just loaded) at 0x005969B8; stream slot 6 (call [vtable+0x18], pointer + byte count; MockBytesIn writes 4 bytes through the
// pointer). g_pSysInterface is a Scene pointer fixture. EAX = (last call result & 0xFFFFFF00) | 1 compared in full. Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00596970.cpp"

namespace {
uint8_t* t6970_base = nullptr;
size_t t6970_len = 0;
uint32_t t6970_pv(const void* p) {
    const uint8_t* q = static_cast<const uint8_t*>(p);
    return (q >= t6970_base && q < t6970_base + t6970_len) ? (uint32_t)(uintptr_t)q : 0xFFFFFFFFu;
}
uint32_t __fastcall t6970_MEA0(void* ecxIn, void*, uint32_t* p) {
    lab::rec(0x0042BEA0, ecxIn, t6970_pv(p));
    for (int k = 0; k < 3; ++k) p[k] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall t6970_MDE0(void* ecxIn, void*, uint32_t* p) {
    lab::rec(0x0042BDE0, ecxIn, t6970_pv(p));
    *p = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall t6970_ME20(void* ecxIn, void*, uint8_t* p) {
    lab::rec(0x0042BE20, ecxIn, t6970_pv(p));
    *p = (uint8_t)lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00596970, 142, FUN_00596970) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00596970;
    lab::CallMocks cm;
    cm.mock(0x0042BEA0, (void*)&t6970_MEA0);
    cm.mock(0x0042BDE0, (void*)&t6970_MDE0);
    cm.mock(0x0042BE20, (void*)&t6970_ME20);
    cm.mock(0x00424320, (void*)&lab::MockU32<0x00424320, uint32_t>::fn);
    cm.sites({0x0059697E, 0x00596996, 0x005969A2, 0x005969B8, 0x005969C6, 0x005969D1, 0x005969DC, 0x005969E7, 0x005969F2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x40];
    t6970_base = self;
    t6970_len = sizeof self;
    lab::MockVT vt;
    vt.set(6, (void*)&lab::MockBytesIn<6>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00596970(self, nullptr, stream); });
    }
}
