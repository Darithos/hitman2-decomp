// Differential test: CElevatorHouse_Command (0x004D22A0, __thiscall(cmd, arg), RET 8, EAX = 0). The low word of cmd is set to one of the six command ids (or none); the high word is random.
// Mocks: 0x00424330 (GeomRefToPtr, thiscall RET 4, on the engine object of lab::SysIf), 0x004D2770 / 0x004D2860 (thiscall RET 4), the embedded object's slots 1 / 15 (one argument each) through a
// MockVT stored at this+0x1EA, and slot 18 of the `arg` object (two arguments: it logs the float bits, so the x87 product [this+0x72] * 10.0 is compared; inputs include NaN / inf / denormals).
// The byte [this+0x2B8] is 0 / non-zero; arg is 0 or the mock object. fnclex before both runs.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CElevatorHouse_Command.cpp"

namespace {
__declspec(noinline) void ceh_fnclex() { __asm { fnclex } }
}

LAB_TEST(0x004D22A0, 257, CElevatorHouse_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004D22A0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x004D2770, (void*)&lab::MockU32<0x004D2770, uint32_t>::fn);
    cm.mock(0x004D2860, (void*)&lab::MockU32<0x004D2860, uint32_t>::fn);
    cm.sites({0x004D22D0, 0x004D22D8, 0x004D22FC, 0x004D2304});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT tvt, avt;
    tvt.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    tvt.set(15, (void*)&lab::MockU32<15, uint32_t>::fn);
    avt.set(18, (void*)&lab::MockU32<18, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x300], argo[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(argo, sizeof argo);
    sys.declare(sc);
    static const uint32_t offs[6] = {0x1D2, 0x1D4, 0x296, 0x298, 0x29E, 0x2A2};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, argo, sizeof argo);
        sys.fill(c.rng);
        lab::putp(self, 0x1EA, tvt.slot);
        lab::putp(argo, 0, avt.slot);
        lab::put32(self, 0x72, lab::specialF32(c.rng));
        if (c.rng.below(2)) self[0x2B8] = 0;
        const uint32_t k = c.rng.below(7);
        uint32_t cmd = c.rng.u32();
        if (k < 6) cmd = (cmd & 0xFFFF0000u) | lab::get32(self, offs[k]) & 0xFFFFu;
        void* arg = (c.rng.below(3) == 0) ? nullptr : (void*)argo;
        lab::Both(c, sc, c.rng.u32(), [&] { ceh_fnclex(); return original(self, cmd, arg); },
                  [&] { ceh_fnclex(); return h2::impl::CElevatorHouse_Command(self, nullptr, cmd, arg); });
    }
}
