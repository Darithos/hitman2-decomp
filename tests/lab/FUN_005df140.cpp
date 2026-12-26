// Differential test: FUN_005df140 (0x005DF140, plain RET) against the original code: `mov eax,[ecx] ; push eax ; call 0x005F4400 ; pop ecx ; ret`. The free 0x005F4400 (__cdecl, one
// argument popped by the stub itself with `pop ecx`) is mocked at the call site 0x005DF143 and returns a random full EAX, which must reach the caller; the logged argument is [this+0].
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005df140.cpp"

namespace {
uint32_t __cdecl FreeMock(void* p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
}

LAB_TEST(0x005DF140, 10, FUN_005df140) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DF140;
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&FreeMock);
    cm.sites({0x005DF143});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj); }, [&] { return h2::impl::FUN_005df140(obj, nullptr); });
    }
}
