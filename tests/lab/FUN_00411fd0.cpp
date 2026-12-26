// Differential test: FUN_00411fd0 (0x00411FD0, __thiscall, no stack arguments, plain RET) against the original code.
// g_pSysInterface (0x006A8C64) is the sysif.h fixture; its byte 0x62 is 0 in about a quarter of the cases. `this` has a mock vtable whose slot 13 (+0x34) is a naked
// pass-through mock: it logs ECX and returns AL = 0 or non-zero, half of the time keeping the entry EAX in bits 8..31 (so the original's EAX = g_pSysInterface preload is checked).
// 0x00410840 (__thiscall RET 4) is mocked at 0x00411FF8 and returns the device block or null; the device bytes 0xC / 0xD / 0xE are 0 or non-zero at random.
// Return value (all of EAX), the call log and the sysif blocks / this / device are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00411fd0.cpp"

namespace {
uint32_t __cdecl FUN_00411fd0_HVf13(void* ecxv, uint32_t eaxIn) {
    lab::rec(13, ecxv);
    const uint32_t r = lab::ret32();
    const uint32_t al = (r & 2) ? ((r >> 8) & 0xFFu) | 1u : 0u;
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | al;
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
__declspec(naked) void FUN_00411fd0_MVf13() {     // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call FUN_00411fd0_HVf13
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00411FD0, 452, FUN_00411fd0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00411FD0;
    lab::CallMocks cm;
    cm.mock(0x00410840, (void*)&lab::MockPtr<0x00410840, uint32_t>::fn);
    cm.sites({0x00411FF8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t dev[0x20];
    lab::MockVT vt;
    vt.set(13, (void*)&FUN_00411fd0_MVf13);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(dev, sizeof dev);
    sys.declare(sc);
    lab::g_retPtrs = {dev, dev, dev, nullptr};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, dev, sizeof dev);
        lab::putp(self, 0, vt.slot);
        sys.fill(c.rng);
        if (c.rng.below(4) == 0) sys.blk[0x62] = 0;
        for (int o = 0xC; o <= 0xE; ++o) if (c.rng.coin()) dev[o] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00411fd0(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
