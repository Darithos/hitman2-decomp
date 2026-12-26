// Differential test: CBar_Command (0x0055F470, RET 8). Direct call 0x0055F4C0 (thiscall, plain RET) mocked at 0x0055F494; virtual slot 34 (+0x88) mocked as a 1-argument method
// whose AL decides the byte store. Drives: cmd == this+0x72 with data null / non-null, cmd == 0x8000 with AL zero / non-zero, any other cmd. The high word of cmd is random (only the low word is compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CBar_Command.cpp"

LAB_TEST(0x0055F470, 80, CBar_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0055F470;
    lab::MockVT vt;
    vt.set(34, (void*)&lab::MockBool<34, void*>::fn);
    lab::CallMocks cm;
    cm.mock(0x0055F4C0, (void*)&lab::MockU32<0x0055F4C0>::fn);
    cm.sites({0x0055F494});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t data[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(data, sizeof data);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, data, sizeof data);
        lab::putp(self, 0, vt.slot);
        const uint32_t pick = c.rng.below(5);
        uint32_t cmd = c.rng.u32();
        if (pick <= 1) { uint16_t w; std::memcpy(&w, self + 0x72, 2); cmd = (cmd & 0xFFFF0000u) | w; }
        else if (pick == 2) cmd = (cmd & 0xFFFF0000u) | 0x8000u;
        void* d = (pick == 1 && c.rng.below(2)) ? nullptr : (void*)data;
        if (pick == 3) { uint16_t w = 0x8000; std::memcpy(self + 0x72, &w, 2); cmd = (c.rng.u32() & 0xFFFF0000u) | 0x8000u; }   // both equal: first branch wins
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, d); }, [&] { return h2::impl::CBar_Command(self, nullptr, cmd, d); });
    }
}
