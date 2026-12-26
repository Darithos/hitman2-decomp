// Differential test: ZHitmanActionStrangulate_Load (0x00524BF0, __thiscall, one argument, RET 4) against the original code. Direct calls mocked as __thiscall with ECX logged: 0x0042BDE0 (stream >> int*,
// one stack argument, called twice; the mock writes a scripted dword through the pointer and logs the receiver only, because the second pointer is a stack address that differs between the two runs;
// the first pointer is this+0x1C, so its store shows in the post-state) and 0x00424330 (GeomRefToPtr, ECX = [[g_pSysInterface]+0x98], one argument = the value the second read produced). g_pSysInterface
// (0x006A8C64) is the SysIf fixture. EAX (the 0x00424330 result, also stored at this+0xC) and the call log are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZHitmanActionStrangulate_Load.cpp"

namespace {
uint32_t __fastcall MRead(void* self, void*, uint32_t* p) {
    lab::rec(0x0042BDE0, self);
    *p = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00524BF0, 60, ZHitmanActionStrangulate_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00524BF0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&MRead);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x00524BFE, 0x00524C0A, 0x00524C1F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHitmanActionStrangulate_Load(self, nullptr, stream); });
    }
}
