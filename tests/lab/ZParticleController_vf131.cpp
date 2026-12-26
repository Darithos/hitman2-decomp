// Differential test: ZParticleController_vf131 (0x004477A0) against the original code. The destructor body 0x004477D0 (thiscall, no stack args) is mocked (call site 0x004477A3),
// the global handler 0x006A8C88 is a logging naked mock (or null: INT3, resumed by a vectored handler of this test and logged). The flags argument is random (only bit 0 counts: bit 0 clear
// on both a zero byte and non-zero bytes with bit 0 clear, and with the bits above bit 7 set). EAX must always be `this`.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZParticleController_vf131.cpp"

namespace {
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t __cdecl HHandler(uint32_t eaxIn) {
    lab::rec(0x00006A88u, nullptr);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Int3HandlerMock() {
    __asm {
        push eax
        call HHandler
        add  esp, 4
        ret
    }
}
} // namespace

LAB_TEST(0x004477A0, 39, ZParticleController_vf131) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004477A0;
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    lab::CallMocks cm;
    cm.mock(0x004477D0, (void*)&lab::MockU32<0x004477D0>::fn);
    cm.sites({0x004477A3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)&Int3HandlerMock);
        uint32_t flags = c.rng.u32();
        switch (c.rng.below(4)) { case 0: flags &= ~1u; break; case 1: flags |= 1u; break; case 2: flags = 0; break; default: break; }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZParticleController_vf131(self, nullptr, flags); });
    }
    RemoveVectoredExceptionHandler(veh);
}
