// Differential test: ZAllocMany_vf183 (0x004606A0) against the original code. The only call (0x00460600, __thiscall, no stack args, plain RET) is mocked.
// The first argument is compared as a 16-bit word with the word at this+0x76: the test makes equal low words with random high words, words that differ in one bit,
// and words whose HIGH half equals the field (a 32-bit compare would then differ). EAX must be exactly 0 (xor eax,eax), the mock's random EAX must not leak.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAllocMany_vf183.cpp"

LAB_TEST(0x004606A0, 21, ZAllocMany_vf183) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);                 // RET 8; EAX = 0
    const Fn original = (Fn)0x004606A0;
    lab::CallMocks cm;
    cm.mock(0x00460600, (void*)&lab::MockU32<0x00460600>::fn);                   // result overwritten by xor eax,eax: random junk
    cm.sites({0x004606AB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint16_t field;
        memcpy(&field, self + 0x76, 2);
        uint32_t a1 = c.rng.u32();
        switch (i & 7) {
            case 0: case 1: a1 = (a1 & 0xFFFF0000u) | field; break;                                  // equal low word, random high word
            case 2: a1 = (uint32_t)field; break;                                                      // exactly equal
            case 3: a1 = (a1 & 0xFFFF0000u) | (uint16_t)(field ^ (1u << (i % 16))); break;           // differs in one bit
            case 4: a1 = ((uint32_t)field << 16) | (uint16_t)(field + 1); break;                      // high half equals the field, low half does not
            case 5: a1 = ((uint32_t)field << 16) | (uint16_t)(field ^ 0x8000u); break;                // differs in the sign bit only
            default: break;                                                                           // random
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZAllocMany_vf183(self, nullptr, a1, a2); });
    }
}
