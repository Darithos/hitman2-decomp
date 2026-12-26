// Differential test: FUN_004a6f40 (0x004A6F40, vtable slot) against the original: clears bit 0x40 of [this+8], calls 0x0042BE80 (__thiscall on the STREAM, one stack argument this+0x72, RET 4, mocked at its
// call site 0x004A6F4C) and returns (call result & 0xFFFFFF00) | 1 (`mov al,1`: only AL written). EAX is compared in full against a random mock result; [this+8] is randomised so the AND is observable.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004a6f40.cpp"

LAB_TEST(0x004A6F40, 22, FUN_004a6f40) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A6F40;
    lab::CallMocks cm;
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);      // __thiscall (ECX = stream), 1 stack argument (RET 4)
    cm.sites({0x004A6F4C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004a6f40(self, nullptr, stream); });
    }
}
