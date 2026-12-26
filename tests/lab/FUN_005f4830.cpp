// Differential test: FUN_005f4830 (0x005F4830) against the original code (__thiscall, four stack arguments, RET 0x10). obj = [this+0x63CA] is a mock COM object: its vtable slot 19 (Unlock) is a
// mock with the COM convention (ECX = the vtable pointer, five stack arguments: obj and the four arguments, RET 0x14 = a __fastcall mock with five stack arguments) that logs ECX and every
// argument (so the ORDER of the four forwarded values is checked) and returns 0 or a random non-zero HRESULT. On failure the error logger 0x005FC2E0 (register convention: ECX = HRESULT,
// EDX = 0x0069DA14, plain RET) is mocked at its call site: it logs both registers and returns a random full EAX. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f4830.cpp"

namespace {
uint32_t __fastcall MLog(uint32_t hr, uint32_t str) {
    lab::rec(0x005FC2E0, (void*)(uintptr_t)hr, str);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005F4830, 51, FUN_005f4830) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005F4830;
    lab::CallMocks cm;
    cm.mock(0x005FC2E0, (void*)&MLog);
    cm.sites({0x005F485B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(19, (void*)&lab::MockZ<19, void*, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    static uint8_t self[0x63F0];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x63CA, obj);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::FUN_005f4830(self, nullptr, a1, a2, a3, a4); });
    }
}
