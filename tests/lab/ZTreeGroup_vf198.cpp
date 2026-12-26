// Differential test: ZTreeGroup_vf198 (0x00456F80) against the original code. Lab v2: both direct calls are mocked:
//   0x005C7860  __thiscall, no stack args (the destructor body)     0x004029D0  __cdecl, one stack arg, the caller pops it (the engine free)
// The field this+0x71 is unaligned. EAX is compared in full: field null -> the caller's EAX at entry (EaxThunk); else the result of the 0x004029D0 call.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZTreeGroup_vf198.cpp"

namespace {
uint32_t __cdecl ZTreeGroup_vf198_FreeMock(uint32_t p) {              // plain RET: the original does `add esp, 4` itself
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
}

LAB_TEST(0x00456F80, 37, ZTreeGroup_vf198) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00456F80);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005C7860, (void*)&lab::MockU32<0x005C7860>::fn);         // __thiscall, no stack args; result overwritten by the next call
    cm.mock(0x004029D0, (void*)&ZTreeGroup_vf198_FreeMock);
    cm.sites({0x00456F8D, 0x00456F93});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        // the child pointer is only passed on (never dereferenced by the mocks): any non-zero value, or null about a third of the time
        const uint32_t child = (c.rng.below(3) == 0) ? 0u : (c.rng.u32() | 1u);
        lab::put32(self, 0x71, child);
        const uint32_t k = c.rng.u32();                                // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTreeGroup_vf198(self, k); });
    }
}
