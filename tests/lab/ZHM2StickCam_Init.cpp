// Differential test: ZHM2StickCam_Init (0x004F4660) against the original code. __thiscall, two stack arguments, RET 8, EAX = 0x004EA6C0's result (its first argument).
// Mocked (thiscall): 0x004F52F0 (no arg, plain RET; site 004F4664), 0x004E9F00 (2 args, RET 8; site 004F4675), 0x004EA6C0 (2 args, RET 8; site 004F46C1: returns its FIRST argument like the real
// callee's `mov eax,[esp+4]`, and sometimes overwrites this+0x12C, so the original's re-read of that field after the call is observable).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2StickCam_Init.cpp"

namespace {
uint32_t __fastcall sk_M6c0(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x004EA6C0, self, a, b);
    const uint32_t k = lab::ret32();
    if (k & 1u) lab::put32(self, 0x12C, lab::ret32());
    return a;
}
}

LAB_TEST(0x004F4660, 135, ZHM2StickCam_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004F4660;
    lab::CallMocks cm;
    cm.mock(0x004F52F0, (void*)&lab::MockU32<0x004F52F0>::fn);
    cm.mock(0x004E9F00, (void*)&lab::MockU32<0x004E9F00, uint32_t, uint32_t>::fn);
    cm.mock(0x004EA6C0, (void*)&sk_M6c0);
    cm.sites({0x004F4664, 0x004F4675, 0x004F46C1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZHM2StickCam_Init(self, nullptr, a1, a2); });
    }
}
