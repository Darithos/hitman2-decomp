// Differential test: ZWaypointBeacon_SendBeaconLocation (0x0050FFD0, thiscall, RET 4 with an unused stack argument). Global fixture g_pSysInterface (lab::SysIf). 0x004206C0 (site 0x0050FFE9),
// 0x00424310 (site 0x0050FFFF) and 0x00424330 (site 0x00510018) are __thiscall mocks with one stack argument returning random values; slot 72 of `this` (three stack arguments: X, word, the 8-byte
// record; RET 12) is a NAKED pass-through that logs ECX, the entry EAX (= X, the preload), both stack values and the CONTENT of the record (not its address) and returns the entry EAX / AL
// replaced / random. EAX compared in full. The stack argument is random (never read).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZWaypointBeacon_SendBeaconLocation.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H72(void* ecxIn, uint32_t eaxIn, uint32_t x, uint32_t w, const uint32_t* rec) {
    lab::rec(72, ecxIn, x, w, rec[0], rec[1], eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M72() {
    __asm {
        push edx
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        push ecx
        call H72
        add  esp, 20
        pop  edx
        ret  12
    }
}
} // namespace

LAB_TEST(0x0050FFD0, 107, ZWaypointBeacon_SendBeaconLocation) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0050FFD0;
    lab::CallMocks cm;
    cm.mock(0x004206C0, (void*)&lab::MockU32<0x004206C0, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x0050FFE9, 0x0050FFFF, 0x00510018});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::MockVT vtS;
    vtS.set(72, (void*)&M72);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vtS.slot);
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unused); }, [&] { return h2::impl::ZWaypointBeacon_SendBeaconLocation(self, nullptr, unused); });
    }
}
