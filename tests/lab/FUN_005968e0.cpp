// Differential test: FUN_005968e0 (0x005968E0). __thiscall, one stack argument (the save stream), RET 4. Mocked: 0x0042BE80 (stream, pointer to 3 dwords: the mock logs the pointer and the 3 dwords
// behind it) at 0x005968EE / 0x0059692D; 0x0042BDC0 (stream, one VALUE) at 0x00596906 / 0x00596922 / 0x00596945 / 0x00596950 / 0x0059695B; 0x00424300 (ECX = [g_pSysInterface+0x98], one value) at
// 0x0059691A; 0x0042BE00 (stream, a zero-extended byte) at 0x0059693A; stream slot 4 (call [vtable+0x10], 2 stack args: pointer + byte count; MockPtrBytesOut logs the pointer, the count and the bytes
// behind it). g_pSysInterface is a Scene pointer fixture. EAX = (last call result & 0xFFFFFF00) | 1 compared in full. Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005968e0.cpp"

namespace {
uint32_t __fastcall t68e0_MBE80(void* ecxIn, void*, const uint32_t* p) {
    lab::rec(0x0042BE80, ecxIn, p, p[0], p[1], p[2]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005968E0, 135, FUN_005968e0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005968E0;
    lab::CallMocks cm;
    cm.mock(0x0042BE80, (void*)&t68e0_MBE80);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x005968EE, 0x00596906, 0x0059691A, 0x00596922, 0x0059692D, 0x0059693A, 0x00596945, 0x00596950, 0x0059695B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x40];
    lab::MockVT vt;
    vt.set(4, (void*)&lab::MockPtrBytesOut<4>::fn);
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_005968e0(self, nullptr, stream); });
    }
}
