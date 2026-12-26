// Differential test: ZSNDOBJ_vf010 (0x00454980) against the original code. Lab v2: the three direct calls are mocked (tests/lab/callmock.h):
//   0x0043B930  __thiscall(this, flag), RET 4, result ignored (the mock logs the full dword the original pushed)
//   0x00454880 / 0x00454950  __thiscall, no stack args, plain RET: random full EAX (the original leaves the callee's EAX in EAX)
// The flag is varied so that its low byte decides while bits 8..31 are random / set / clear (the original tests BL only).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSNDOBJ_vf010.cpp"

LAB_TEST(0x00454980, 40, ZSNDOBJ_vf010) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);       // RET 4; EAX = the result of 0x00454880 / 0x00454950
    const Fn original = (Fn)0x00454980;
    lab::CallMocks cm;
    cm.mock(0x0043B930, (void*)&lab::MockU32<0x0043B930, uint32_t>::fn);
    cm.mock(0x00454880, (void*)&lab::MockU32<0x00454880>::fn);
    cm.mock(0x00454950, (void*)&lab::MockU32<0x00454950>::fn);
    cm.sites({0x00454989, 0x00454994, 0x0045499E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];                          // two different `this` objects
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        uint32_t flag = c.rng.u32();
        switch (i & 15) {
            case 0: flag = 0; break;
            case 1: flag = 1; break;
            case 2: flag = 0x100u; break;                      // low byte clear, bit 8 set: must take the zero branch
            case 3: flag = 0xFFFFFF00u; break;                 // low byte clear, everything above set
            case 4: flag = 0xFFu; break;
            case 5: flag = 0x80u; break;
            case 6: flag = 0x01000001u; break;                 // low byte non-zero, high bytes set
            case 7: flag = c.rng.u32() & 0xFFFFFF00u; break;   // random upper bits, low byte clear
            case 8: flag = (c.rng.u32() & 0xFFFFFF00u) | 1u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::ZSNDOBJ_vf010(self, nullptr, flag); });
    }
}
