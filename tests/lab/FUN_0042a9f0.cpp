// Differential test: FUN_0042a9f0 (0x0042A9F0) against the original code. __thiscall (ECX = this is handed on to 0x0042A9B0, which reads it first), one stack argument (RET 4), a 0x204-byte local
// scratch record. Callees mocked: 0x0042A9B0 (RET 8: (a, &record), mocked at 0x0042AA00, zero result about half of the time) which FILLS the whole 0x204-byte record (R2: the callee may write the
// whole frame region; the last dword at +0x200 is written too), and 0x0042A790 (__thiscall, plain RET, mocked at 0x0042AA0D) which returns a random full EAX. The stack addresses of the two runs'
// records differ, so the mocks log CONTENTS (the first eight dwords and the last dword of the record), never the address.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0042a9f0.cpp"

namespace {
uint32_t __fastcall M9B0(void* self, void*, uint32_t a, void* rec) {
    lab::rec(0x0042A9B0, self, a);
    uint8_t* const p = static_cast<uint8_t*>(rec);
    std::memset(p, (int)(lab::ret32() & 0xFF), 0x204);
    for (int i = 0; i < 8; ++i) lab::put32(p, 4 * i, lab::ret32());
    lab::put32(p, 0x200, lab::ret32());
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall M790(void* rec, void*) {
    const uint8_t* const p = static_cast<const uint8_t*>(rec);
    lab::rec(0x0042A790, nullptr, lab::get32(p, 0), lab::get32(p, 4), lab::get32(p, 8), lab::get32(p, 12), lab::get32(p, 16), lab::get32(p, 20), lab::get32(p, 24), lab::get32(p, 28), lab::get32(p, 0x200));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042A9F0, 54, FUN_0042a9f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042A9F0;
    lab::CallMocks cm;
    cm.mock(0x0042A9B0, (void*)&M9B0);
    cm.mock(0x0042A790, (void*)&M790);
    cm.sites({0x0042AA00, 0x0042AA0D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_0042a9f0(self, nullptr, a); });
    }
}
