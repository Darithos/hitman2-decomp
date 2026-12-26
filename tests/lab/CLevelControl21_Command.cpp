// Differential test: CLevelControl21_Command (0x004FAFF0, thiscall, RET 8). Global fixture g_pSysInterface (lab::SysIf). The taken path needs LOWORD(command) == word[this+0x27A] (set in about
// half of the iterations, the high word of the command random) and byte[this+0x279] != 0 (zero in a quarter of them). [this+0x6E] points at a mock box object whose vtable slot 72 (THREE stack
// arguments: obj, id, 0; RET 12) is a plain mock; 0x004206E0 (site 0x004FB030, RET 16, four stack arguments) and 0x005063E0 (site 0x004FB049, RET 8) are mocked and return random values, so the
// call log shows the register-call arguments, the id handed to slot 72, the leftover `0` as its third argument and the command / param handed to the base handler. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CLevelControl21_Command.cpp"

LAB_TEST(0x004FAFF0, 99, CLevelControl21_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004FAFF0;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x005063E0, (void*)&lab::MockU32<0x005063E0, uint32_t, uint32_t>::fn);
    cm.sites({0x004FB030, 0x004FB049});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t box[0x40];
    lab::MockVT vtB;
    vtB.set(72, (void*)&lab::MockU32<72, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(box, sizeof box);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, box, sizeof box);
        sys.fill(c.rng);
        lab::putp(box, 0, vtB.slot);
        lab::putp(self, 0x6E, box);
        uint32_t cmd = c.rng.u32();
        if (i % 2 == 0) { uint16_t w; std::memcpy(&w, self + 0x27A, 2); cmd = (cmd & 0xFFFF0000u) | w; }
        if (i % 4 == 1) self[0x279] = 0;
        else if (i % 4 == 2) self[0x279] = 1;
        void* const param = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, param); }, [&] { return h2::impl::CLevelControl21_Command(self, nullptr, cmd, param); });
    }
}
