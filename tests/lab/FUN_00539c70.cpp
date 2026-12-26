// Differential test: FUN_00539c70 (0x00539C70, plain RET). Direct callees mocked: 0x00424330 (GeomRefToPtr, __thiscall, 1 stack argument; returns a pointer from g_retPtrs or null) at 0x00539C81 and
// 0x00424310 (GeomPtrToRef, __thiscall, 1 stack argument; zero about half of the time) at 0x00539CB6. The object's vtable: slot 115 (+0x1CC, 1 argument, AL result with junk above) and slot 308
// (+0x4D0, no argument) as a NAKED mock that returns its entry EAX unchanged / only AL replaced / random, and logs the entry EAX (the vtable pointer) so a missing preload fails.
// Global fixture: 0x006A8C64 (g_pSysInterface, via sysif.h).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00539c70.cpp"

namespace {
uint32_t __cdecl soi_9c70_H(uint32_t eaxIn, void* ecxIn) {
    lab::rec(308, ecxIn, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void soi_9c70_M() { __asm { push ecx
                                              push eax
                                              call soi_9c70_H
                                              add  esp, 8
                                              ret } }
} // namespace

LAB_TEST(0x00539C70, 83, FUN_00539c70) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00539C70;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockZ<0x00424310, uint32_t>::fn);
    cm.sites({0x00539C81, 0x00539CB6});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    vt.set(308, (void*)&soi_9c70_M);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    lab::g_retPtrs = {obj, nullptr};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00539c70(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
