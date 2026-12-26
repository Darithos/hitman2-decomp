// Differential test: CHM2Button_vf006 (0x005343E0) against the original code. Lab v2: the direct calls 0x004BF1F0 (ZCONTROL part, __thiscall, 1 stack arg, RET 4)
// and 0x00533D60 (+0xB4 part, __thiscall, 1 stack arg, RET 4) are mocked. The 0x004BF1F0 mock returns EAX with AL == 0 but random upper bits (the original tests
// only AL and then leaves the callee's full EAX), 0, or a non-zero AL with random upper bits; the second mock returns a scripted full 32-bit value.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2Button_vf006.cpp"

namespace {
uint32_t __fastcall Mock4BF1F0(void* self, void*, uint32_t stream) {
    lab::rec(0x004BF1F0, self, stream);
    for (size_t k = 0; k < 0xC4; k += 4) lab::put32(self, k, lab::ret32());
    const uint32_t k = lab::ret32();
    const uint32_t r = lab::ret32();
    switch (k & 3) {
        case 0: return r & 0xFFFFFF00u;                       // AL == 0, junk in bits 8..31
        case 1: return 0u;
        case 2: return r | 1u;                                // AL != 0
        default: return (r & 0xFFFFFF00u) | (1u + (r & 0x7Fu));
    }
}
uint32_t __fastcall Mock533D60(void* self, void*, uint32_t stream) {
    lab::rec(0x00533D60, self, stream);
    lab::put32(self, 4, lab::ret32());                                         // the +0xB4 sub-object: dwords +4 and +8
    lab::put32(self, 8, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005343E0, 40, CHM2Button_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005343E0;
    lab::CallMocks cm;
    cm.mock(0x004BF1F0, (void*)&Mock4BF1F0);
    cm.mock(0x00533D60, (void*)&Mock533D60);
    cm.sites({0x005343E9, 0x005343FE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t stream = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::CHM2Button_vf006(self, nullptr, reinterpret_cast<void*>(static_cast<uintptr_t>(stream))); });
    }
}
