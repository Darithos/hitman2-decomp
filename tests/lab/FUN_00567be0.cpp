// Differential test: FUN_00567be0 (0x00567BE0, scalar deleting destructor) against the original code (__thiscall, RET 4). The direct call 0x004029D0 (operator_delete, __cdecl, one
// argument; it reads no ECX: its first instruction loads ECX from a global) is mocked and logs its argument. The vtable store at [this] is compared in the post-state; EAX = this is
// compared in full; bit 0 of the flags is driven both ways.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00567be0.cpp"

namespace {
void __cdecl FUN_00567be0_MDelete(void* p) { lab::rec(0x004029D0, nullptr, p); }
} // namespace

LAB_TEST(0x00567BE0, 31, FUN_00567be0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00567BE0;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&FUN_00567be0_MDelete);
    cm.sites({0x00567BF1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_00567be0(self, nullptr, flags); });
    }
}
