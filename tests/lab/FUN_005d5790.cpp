// Differential test: FUN_005d5790 (0x005D5790, scalar deleting destructor) against the original code. The only callee, operator_delete 0x005F4400 (__cdecl, one argument), is mocked at its call
// site 0x005D57A1; the mock logs the pointer. EAX = this is compared in full; the vtable pointer store ([this] = 0x006610E0, post-state) and the flag bit 0 (both ways; the upper flag bits
// are random) are checked.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d5790.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x005F4400, nullptr, p); }
} // namespace

LAB_TEST(0x005D5790, 31, FUN_005d5790) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005D5790;
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&MDelete);                               // __cdecl
    cm.sites({0x005D57A1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005d5790(self, nullptr, flags); });
    }
}
