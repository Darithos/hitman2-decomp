// Differential test: FUN_005e6de0 (0x005E6DE0) against the original code (__thiscall, two arguments s and a2, RET 8):
//   pair = { s, a2 } (the original's OWN stack argument slots) ; s.vf23(&pair) ; v = 0x005E7880(ECX = pair[1], pair[0]) ; [this] = v ; r1 = s.vf21(this+4) ; return s.vf21(this+6)
// s's slot 23 is a mock that logs the 8 bytes the pointer refers to (the pair as it was handed over: the arguments themselves, so an uninitialised local shows up) and then writes 0, 1 or 2 of
// the dwords with random values (a callee that fills less than the pair leaves the argument values in it); slot 21 (one stack argument, RET 4) is a NAKED EAX pass-through mock (entry EAX =
// the vtable pointer / the first result) that logs ECX, the argument and the entry EAX. 0x005E7880 (__thiscall, one argument, RET 4, EAX written in full) is mocked at 0x005E6DFD: it
// logs its ECX and argument, i.e. both pair dwords. Full EAX and the stored dword compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e6de0.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl PH(uint32_t id, uint32_t eaxIn, void* self, const uint32_t* a, int n) {
    lab::rec(id, self);
    for (int i = 0; i < n; ++i) lab::g_env.log.push_back(a[i]);
    lab::g_env.log.push_back(eaxIn);
    return Leak(eaxIn);
}
#define PASS_MOCK(NAME, ID, N, RETN) \
    __declspec(naked) void NAME() { __asm lea edx, [esp + 4] __asm push N __asm push edx __asm push ecx __asm push eax __asm push ID __asm call PH __asm add esp, 20 __asm ret RETN }
PASS_MOCK(M21, 21, 1, 4)
uint32_t __fastcall M23(void* self, void*, uint32_t* pair) {
    lab::rec(23, self, pair[0], pair[1]);                       // the pair as handed over
    const uint32_t k = lab::ret32() % 4;
    if (k == 1 || k == 3) pair[0] = lab::ret32();
    if (k == 2 || k == 3) pair[1] = lab::ret32();
    return lab::ret32();
}
}

LAB_TEST(0x005E6DE0, 63, FUN_005e6de0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005E6DE0;
    lab::MockVT svt;
    svt.set(21, (void*)&M21);
    svt.set(23, (void*)&M23);
    lab::CallMocks cm;
    cm.mock(0x005E7880, (void*)&lab::MockU32<0x005E7880, uint32_t>::fn);
    cm.sites({0x005E6DFD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], s[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(s, sizeof s);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, s, sizeof s);
        lab::putp(s, 0, svt.slot);
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, s, a2); }, [&] { return h2::impl::FUN_005e6de0(self, nullptr, s, a2); });
    }
}
