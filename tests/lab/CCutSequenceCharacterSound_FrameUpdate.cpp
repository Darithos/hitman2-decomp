// Differential test: CCutSequenceCharacterSound_FrameUpdate (0x00496960, __thiscall, plain RET, x87 compare whose status word reaches EAX) against the original code. Global fixture
// g_pSysInterface (+0x98 = the engine object, ECX of the mocked 0x004242C0: 1 stack arg, RET 4, returns a sound block or 0). The sound block holds a float at +0x68 (zero, positive,
// negative, quiet NaN, ordinary): the compare against 0.0 gives every C0/C2/C3 combination. Virtual slots of this: 40 (no stack arg, MockU32) and 23 (2 stack args, NAKED pass-through:
// entry EAX = the vtable pointer returned / only AL replaced / zero / random; the entry EAX is logged so a missing preload fails). The flag byte this+0x1AB, this+0x8E and this+0x96
// are driven to zero / non-zero. fnclex runs (non-lambda helper) before both calls. Run at FNLAB_PC=24 / 53 / 64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CCutSequenceCharacterSound_FrameUpdate.cpp"

namespace {
__declspec(noinline) void cscs_clearFpu() { __asm { fnclex } }
uint32_t __cdecl cscs_H23(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(23, self, a, b, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return 0u;
        default: return lab::ret32();
    }
}
__declspec(naked) void cscs_M23() { __asm { push dword ptr [esp + 8]
                                           push dword ptr [esp + 8]
                                           push ecx
                                           push eax
                                           call cscs_H23
                                           add  esp, 16
                                           ret  8 } }
} // namespace

LAB_TEST(0x00496960, 94, CCutSequenceCharacterSound_FrameUpdate) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00496960;
    lab::MockVT vt;
    vt.set(40, (void*)&lab::MockU32<40>::fn);
    vt.set(23, (void*)&cscs_M23);
    lab::CallMocks cm;
    cm.mock(0x004242C0, (void*)&lab::MockPtr<0x004242C0, uint32_t>::fn);
    cm.sites({0x0049698E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t snd[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(snd, sizeof snd);
    sys.declare(sc);
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(snd);
    lab::g_retPtrs.push_back(nullptr);
    lab::g_retPtrs.push_back(snd);
    static const uint32_t pats[] = {0x00000000u, 0x80000000u, 0x3F800000u, 0xBF800000u, 0x7FC00000u, 0x00000001u, 0x7F800000u, 0xFF800000u};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, snd, sizeof snd);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::put32(snd, 0x68, (c.rng.below(3) == 0) ? c.rng.u32() & 0x7F7FFFFFu : pats[c.rng.below(8)]);
        if (c.rng.below(4) == 0) self[0x1AB] = 0;                                  // flag clear: straight to slot 23
        if (c.rng.below(5) == 0) lab::put32(self, 0x8E, 0);
        if (c.rng.below(5) == 0) lab::put32(self, 0x96, 0);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { cscs_clearFpu(); return original(self); },
                  [&] { cscs_clearFpu(); return h2::impl::CCutSequenceCharacterSound_FrameUpdate(self, nullptr); });
    }
}
