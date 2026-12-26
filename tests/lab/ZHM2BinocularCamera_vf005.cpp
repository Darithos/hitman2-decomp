// Differential test: ZHM2BinocularCamera_vf005 (0x004EBF20) against the original code. Lab v2: the direct calls are mocked (tests/lab/callmock.h), all __thiscall RET 4:
//   0x00435730  (this, stream): returns a random full EAX whose AL is 0 about a quarter of the time (the early exit returns that EAX unchanged, all 32 bits)
//   0x0042BE00 / 0x0042BDC0 (stream, value), 0x0042BEC0 (stream, pointer): log `this` and the argument, return a random full EAX (the second 0x0042BDC0 call uses the first one's result as
//               `this`; the final EAX is (result of 0x0042BEC0 & 0xFFFFFF00) | 1 and is compared in full)
// The argument-less second 0x0042BDC0 call of the original takes the leftover pushed value as its argument: the log shows which value each call received. The 0x1C6 / 0x1C7 bytes are
// compared as zero-extended dwords, the dwords at 0x1CC / 0x1D0 / 0x1C8 are distinct random values (a swapped read order shows up in the log).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2BinocularCamera_vf005.cpp"

namespace {
uint32_t __fastcall M435730(void* self, void*, uint32_t stream) {
    lab::rec(0x00435730, self, stream);
    uint32_t r = lab::ret32();
    if ((lab::ret32() & 3) == 0) r &= 0xFFFFFF00u;                                    // AL == 0: the base class "failed"
    return r;
}
} // namespace

LAB_TEST(0x004EBF20, 118, ZHM2BinocularCamera_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004EBF20;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x00435730, (void*)&M435730);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, U>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, U>::fn);
    cm.mock(0x0042BEC0, (void*)&lab::MockU32<0x0042BEC0, U>::fn);
    cm.sites({0x004EBF29, 0x004EBF42, 0x004EBF52, 0x004EBF60, 0x004EBF75, 0x004EBF7C, 0x004EBF8A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1E0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const st = (c.rng.u32() & 3) ? (void*)(uintptr_t)(0x30000000u + (c.rng.u32() & 0xFFFFFFu)) : (void*)(uintptr_t)c.rng.u32();   // only passed on, never dereferenced
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); }, [&] { return h2::impl::ZHM2BinocularCamera_vf005(self, nullptr, st); });
    }
}
