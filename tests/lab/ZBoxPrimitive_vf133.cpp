// Differential test: ZBoxPrimitive_vf133 (0x0044C0F0) against the original code. The only call, 0x0043BBF0 (__thiscall, one stack arg, RET 4; ECX = this passes straight through),
// is mocked: it logs `this` and the argument and returns a random full EAX whose AL is zero about a quarter of the time (upper bits then still random, so a full-register test
// instead of `test al,al` would be caught). The FULL EAX is compared: the original's `setnz al` leaves bits 8..31 of the call's result alone.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoxPrimitive_vf133.cpp"

namespace {
uint32_t __fastcall M43BBF0(void* self, void*, void* arg) {
    lab::rec(0x0043BBF0, self, arg);
    uint32_t r = lab::ret32();
    switch (lab::ret32() & 7) {
        case 0: case 1: r &= 0xFFFFFF00u; break;                  // AL == 0
        case 2: r = (r & 0xFFFFFF00u) | 1u; break;                // AL == 1 (the only value the real callee returns)
        case 3: r = 0u; break;
        case 4: r = 0xFFFFFF00u; break;
        default: break;                                           // random AL
    }
    return r;
}
} // namespace

LAB_TEST(0x0044C0F0, 18, ZBoxPrimitive_vf133) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0044C0F0;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&M43BBF0);
    cm.sites({0x0044C0F5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        void* const self = (c.rng.u32() & 1) ? static_cast<void*>(obj) : reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));   // only passed on (ECX), never dereferenced
        void* const arg = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZBoxPrimitive_vf133(self, nullptr, arg); });
    }
}
