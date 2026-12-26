// Differential test: FUN_0046f990 (0x0046F990, __thiscall, one ignored stack argument, RET 4) against the original code. 0x0046F9B0 (the init body: __thiscall, no stack argument, plain RET) is
// mocked: it logs ECX and the dword at this+0x35 AT THE TIME OF THE CALL (the original clears it before the call, so a late store shows up in the log) and sometimes rewrites that dword and the
// byte at this+0 afterwards (the original's EAX = this must not be the callee's random result). EAX is compared in full; the owner argument is random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0046f990.cpp"

namespace {
uint32_t __fastcall M46F9B0(void* self, void*) {
    lab::rec(0x0046F9B0, self, lab::get32(self, 0x35));
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(self, 0x35, lab::ret32());
    return r;
}
} // namespace

LAB_TEST(0x0046F990, 21, FUN_0046f990) {
    typedef void*(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0046F990;
    lab::CallMocks cm;
    cm.mock(0x0046F9B0, (void*)&M46F9B0);
    cm.sites({0x0046F99A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x50];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const owner = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, owner); }, [&] { return h2::impl::FUN_0046f990(self, nullptr, owner); });
    }
}
