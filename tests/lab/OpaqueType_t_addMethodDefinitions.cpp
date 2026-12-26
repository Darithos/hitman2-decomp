// Differential test: OpaqueType_t_addMethodDefinitions (0x005DE720, RET 4) against the original code. Lab v2: addMethod 0x005DF170 (__thiscall RET 12: ECX = list + three string pointers) and
// registerCallMethod 0x005DE6E0 (RET 4; ECX = this is passed on and logged) are mocked and return random full EAX values; the byte list[0xC] is driven through 0, 1, 0x80, 0xFF and random
// (only the whole byte matters; `test al,al`). The full EAX is compared: with the byte 0 it is addMethod's EAX with AL cleared, else registerCallMethod's EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/OpaqueType_t_addMethodDefinitions.cpp"

LAB_TEST(0x005DE720, 54, OpaqueType_t_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005DE720;
    lab::CallMocks cm;
    cm.mock(0x005DF170, (void*)&lab::MockU32<0x005DF170, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x005DE6E0, (void*)&lab::MockU32<0x005DE6E0, uint32_t>::fn);
    cm.sites({0x005DE739, 0x005DE74C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x20];
    alignas(16) uint8_t list[2][0x20];
    lab::Scene sc;
    for (auto& s : self) sc.add(s, sizeof s);
    for (auto& s : list) sc.add(s, sizeof s);
    for (int i = 0; i < 4000; ++i) {
        for (auto& s : self) lab::fill(c.rng, s, sizeof s);
        for (auto& s : list) lab::fill(c.rng, s, sizeof s);
        void* const th = self[c.rng.u32() & 1];
        void* const li = list[c.rng.u32() & 1];
        switch (i & 7) {
            case 0: ((uint8_t*)li)[0xC] = 0; break;
            case 1: ((uint8_t*)li)[0xC] = 1; break;
            case 2: ((uint8_t*)li)[0xC] = 0x80; break;
            case 3: ((uint8_t*)li)[0xC] = 0xFF; break;
            case 4: ((uint8_t*)li)[0xC] = 0; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(th, li); },
                  [&] { return h2::impl::OpaqueType_t_addMethodDefinitions(th, nullptr, li); });
    }
}
