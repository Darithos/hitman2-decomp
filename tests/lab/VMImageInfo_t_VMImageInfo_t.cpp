// Differential test: VMImageInfo_t_VMImageInfo_t (0x005DD260, __thiscall, no stack argument, plain RET) against the original code. The member constructor 0x0061A010 (plain RET, ECX = this+0x14 / this+0x24,
// 14 bytes; mocked at its two call sites 0x005DD271 and 0x005DD279) logs ECX and returns a random EAX (the original overwrites EAX with `mov eax,esi` afterwards). The object is a random 0x120-byte block:
// every field the constructor stores is compared after the run, together with the untouched gaps. EAX = this (compared in full).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/VMImageInfo_t_VMImageInfo_t.cpp"

LAB_TEST(0x005DD260, 172, VMImageInfo_t_VMImageInfo_t) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x005DD260;
    lab::CallMocks cm;
    cm.mock(0x0061A010, (void*)&lab::MockU32<0x0061A010>::fn);
    cm.sites({0x005DD271, 0x005DD279});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::VMImageInfo_t_VMImageInfo_t(self, nullptr); });
    }
}
