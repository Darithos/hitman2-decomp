// Differential test: FUN_005faa90 (0x005FAA90, 62 bytes) against the original code: constructor, __thiscall without stack arguments, EAX = this (compared in full).
// The object block is random before each call (the post-state shows every store and every byte left alone, the odd offsets included). The allocator 0x005D4FD0
// (cdecl, one stack argument; the caller pops it) is mocked at its only site 0x005FAABF: it logs the size (0x40000) and returns a random dword (stored at +0x43).
// The mock does not log ECX: 0x005D4FD0 never reads ECX (it overwrites it on one path and tail-jumps to the cdecl CRT malloc 0x005A0D7B on the other).
// Size 62 checked against the exe bytes with capstone: the plain RET at 0x005FAACD is the last instruction (0x005FAACE.. is padding / the next function).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005faa90.cpp"

namespace {
uint32_t __cdecl F5FAA90_Alloc(uint32_t n) {
    lab::rec(0x005D4FD0, nullptr, n);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005FAA90, 62, FUN_005faa90) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FAA90;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&F5FAA90_Alloc);
    cm.sites({0x005FAABF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005faa90(self, nullptr); });
    }
}
