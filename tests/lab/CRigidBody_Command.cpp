// Differential test: CRigidBody_Command (0x004E4C30, __thiscall(cmd, a2), RET 8) against the original code. this (a 0x200-byte block with a MockVT: slot 33, one stack argument) holds eleven registered command words
// (+0x76 +0x78 +0x7A +0x7C +0x7E +0x80 +0x82 +0x84 +0x86 +0x88 +0x8A) drawn from {1..5}, so several handlers match one command; cmd is drawn from {0..6} with random junk in the upper 16 bits (only the low word is compared).
// Direct callees (mocked, sites 0x004E4C62 0x004E4C74 0x004E4C82 0x004E4C90 0x004E4C9D 0x004E4CAE): 0x004E5B50 (plain-RET thiscall, twice), 0x004E5880 / 0x004E5A70 / 0x004E59B0 / 0x004E64F0 (__thiscall RET 4: log ECX
// and the argument). EAX = 0. The byte stores / dword copies are compared by the Scene. LIMIT: the real handlers are not run.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CRigidBody_Command.cpp"

namespace {
uint32_t __fastcall k4c30_A(void* self, void*) { lab::rec(0x004E5B50, self); return lab::ret32(); }
}

LAB_TEST(0x004E4C30, 208, CRigidBody_Command) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t, void*);
    const Fn original = (Fn)0x004E4C30;
    lab::CallMocks cm;
    cm.mock(0x004E5B50, (void*)&k4c30_A);
    cm.mock(0x004E5880, (void*)&lab::MockU32<0x004E5880, uint32_t>::fn);
    cm.mock(0x004E5A70, (void*)&lab::MockU32<0x004E5A70, uint32_t>::fn);
    cm.mock(0x004E59B0, (void*)&lab::MockU32<0x004E59B0, uint32_t>::fn);
    cm.mock(0x004E64F0, (void*)&lab::MockU32<0x004E64F0, uint32_t>::fn);
    cm.sites({0x004E4C62, 0x004E4C74, 0x004E4C82, 0x004E4C90, 0x004E4C9D, 0x004E4CAE});
    if (!cm.ok()) c.fail("call mocks not set up");
    alignas(16) uint8_t self[0x200], A2[0x20];
    lab::MockVT vt;
    vt.set(33, (void*)&lab::MockU32<33, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(A2, sizeof A2);
    static const uint32_t offs[] = {0x76, 0x78, 0x7A, 0x7C, 0x7E, 0x80, 0x82, 0x84, 0x86, 0x88, 0x8A};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, A2, sizeof A2);
        lab::putp(self, 0, vt.slot);
        for (uint32_t o : offs) { const uint16_t w = (uint16_t)(1 + c.rng.below(5)); std::memcpy(self + o, &w, 2); }
        const uint32_t cmd = (c.rng.u32() & 0xFFFF0000u) | c.rng.below(7);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, cmd, A2); }, [&] { return h2::impl::CRigidBody_Command(self, nullptr, cmd, A2); });
    }
}
