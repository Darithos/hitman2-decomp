// Differential test: FUN_004fbe70 (0x004FBE70) against the original code. __thiscall, two stack arguments (RET 8, the second is never read), EAX = 0. The word compare (low 16 bits of the
// first argument against the word at this+0x76) is driven equal and unequal, including cases that differ only in the upper half of the argument (ignored). On the equal path the direct
// call 0x00424330 (__thiscall, one stack argument; mocked at 0x004FBE8E, returns 0 about half of the time) gets ECX = [g_pSysInterface]+0x98 (fixture lab::SysIf) and the dword at this+0x72;
// a non-zero result is passed with the word at this+0x78 and 0 to slot 72 of the object stored at this+0x6E (vtable mock, three stack arguments).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004fbe70.cpp"

LAB_TEST(0x004FBE70, 64, FUN_004fbe70) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004FBE70;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockZ<0x00424330, uint32_t>::fn);
    cm.sites({0x004FBE8E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vtObj;
    vtObj.set(72, (void*)&lab::MockU32<72, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vtObj.slot);
        lab::putp(self, 0x6E, obj);
        uint16_t w;
        std::memcpy(&w, self + 0x76, 2);
        uint32_t id = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: id = (id & 0xFFFF0000u) | w; break;                    // equal low words, random upper half
            case 1: id = (id & 0xFFFF0000u) | (uint16_t)(w ^ (1u << c.rng.below(16))); break;   // one bit apart
            case 2: id = (uint32_t)w; break;                              // exactly equal
            default: break;                                                // random
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, a2); }, [&] { return h2::impl::FUN_004fbe70(self, nullptr, id, a2); });
    }
}
