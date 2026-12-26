// Differential test: FUN_0041b310 (0x0041B310) against the original code: scalar deleting destructor. Direct callees mocked (tests/lab/callmock.h):
//   0x0041B330  destructor body: __thiscall, no stack arguments, plain RET (reads ECX); its result does not reach EAX (MockVoid logs ECX)
//   0x004029D0  operator delete: __cdecl, 1 stack argument (the caller does `add esp,4`), loads ECX itself: a __cdecl mock that logs the pointer
//   `flags & 1` is driven both ways (the other flag bits are random); EAX = this.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041b310.cpp"

namespace {
void __cdecl M4029D0(void* p) { lab::rec(0x004029D0, nullptr, p); }
} // namespace

LAB_TEST(0x0041B310, 30, FUN_0041b310) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041B310;
    lab::CallMocks cm;
    cm.mock(0x0041B330, (void*)&lab::MockVoid<0x0041B330>::fn);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x0041B313, 0x0041B320});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return (uint32_t)(uintptr_t)original(self, flags); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_0041b310(self, nullptr, flags); });
    }
}
