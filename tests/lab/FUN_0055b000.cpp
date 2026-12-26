// Differential test: FUN_0055b000 (0x0055B000, __thiscall without stack argument, plain RET) against the original code. this = a static 0x2800-byte block filled with random bytes (so every store is visible as a change).
// The base constructor 0x00531000 (plain-RET thiscall; mocked at site 0x0055B003) logs ECX. EAX = this; the whole object is compared by the Scene. LIMIT: the real base constructor (SEH-framed) is not run.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0055b000.cpp"

namespace {
uint32_t __fastcall kb000_Base(void* self, void*) { lab::rec(0x00531000, self); return lab::ret32(); }
}

LAB_TEST(0x0055B000, 202, FUN_0055b000) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x0055B000;
    lab::CallMocks cm;
    cm.mock(0x00531000, (void*)&kb000_Base);
    cm.sites({0x0055B003});
    if (!cm.ok()) c.fail("call mocks not set up");
    static alignas(16) uint8_t self[0x2800];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr); }, [&] { return h2::impl::FUN_0055b000(self, nullptr); });
    }
}
