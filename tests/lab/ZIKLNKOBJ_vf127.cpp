// Differential test: ZIKLNKOBJ_vf127 (0x004701B0) against the original code. Lab v2: both direct callees are mocked (tests/lab/callmock.h).
//   0x004705C0  __thiscall(this), plain RET (the destructor body); result ignored
//   0x0043EE40  __cdecl(this) (the caller pops the argument: `add esp,4`); result ignored. Mocked with a __cdecl mock.
// The flags argument is random (bit 0 set about half of the time). The original ends in `mov eax,esi`: EAX = this, full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf127.cpp"

namespace {
uint32_t __cdecl M43EE40(void* p) {
    lab::rec(0x0043EE40, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004701B0, 30, ZIKLNKOBJ_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004701B0;
    lab::CallMocks cm;
    cm.mock(0x004705C0, (void*)&lab::MockU32<0x004705C0>::fn);
    cm.mock(0x0043EE40, (void*)&M43EE40);
    cm.sites({0x004701B3, 0x004701C0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZIKLNKOBJ_vf127(self, nullptr, flags); });
    }
}
