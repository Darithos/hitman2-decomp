// Differential test: FUN_005fb1b0 (0x005FB1B0) against the original code: __thiscall, no stack argument. A direct call 0x005A1A7E (__cdecl, one argument; mocked at 0x005FB1BE) and two IAT calls
// (SetEvent slot 0x0063B1CC, WaitForSingleObject slot 0x0063B074). LIMIT: the lab maps the exe with unresolved imports, so the real APIs never run: the test patches the two IAT dwords (in the lab's private
// copy of the image) with __stdcall mocks that log their arguments (handles, the 0x1388 timeout) and return a full random EAX (WaitForSingleObject's EAX is the function's EAX), and restores the slots.
// That checks the slots, the arguments, the order, the re-read of [this+0x282], and EAX; it does not check what the real APIs do.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005fb1b0.cpp"

namespace {
uint32_t __cdecl MFree5A1A7E(uint32_t p) {
    lab::rec(0x005A1A7E, nullptr, p);
    return lab::ret32();
}
uint32_t __stdcall MSetEvent(uint32_t h) {
    lab::rec(0x0063B1CCu, nullptr, h);
    return lab::ret32();
}
uint32_t __stdcall MWait(uint32_t h, uint32_t ms) {
    lab::rec(0x0063B074u, nullptr, h, ms);
    return lab::ret32();
}
struct IatPatch {
    uintptr_t slot; uint32_t old;
    IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x005FB1B0, 75, FUN_005fb1b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FB1B0;
    lab::CallMocks cm;
    cm.mock(0x005A1A7E, (void*)&MFree5A1A7E);
    cm.sites({0x005FB1BE});
    if (!cm.ok()) c.fail("call mock setup failed");
    IatPatch p1(0x0063B1CC, (void*)&MSetEvent);
    IatPatch p2(0x0063B074, (void*)&MWait);
    alignas(16) static uint8_t self[0x2C0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 0x28E, 0);
        if (c.rng.below(3) == 0) lab::put32(self, 0x282, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fb1b0(self, nullptr); });
    }
}
