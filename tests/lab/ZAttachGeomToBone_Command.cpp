// Differential test: ZAttachGeomToBone_Command (0x004B2A20) against the original code. __thiscall(this, a1, a2), RET 8. Virtual slots 33 and 34 of this (no stack argument, RET 0) are
// mocks that log ECX; the first one often overwrites the word at this+0x74 (equal to the id or not) (the original re-reads it after the first call, so a reimplementation that read it earlier differs). The command id
// is driven equal to the word at +0x72, to the word at +0x74, to both, and to neither (upper half of a1 random: only the low word is compared). EAX = 0 is compared in full.
#include "lab.h"
#include "../../src/game/ZAttachGeomToBone_Command.cpp"

namespace {
uint8_t* g_self = nullptr;
uint16_t g_id = 0;
uint32_t __fastcall M33(void* self, void*) {
    lab::rec(33, self);
    const uint32_t r = lab::ret32();
    if (r & 3) {                                                                  // 3/4 of the calls rewrite the word at +0x74: equal to the id or not
        const uint16_t w = (r & 1) ? g_id : static_cast<uint16_t>(g_id ^ 0x0100u);
        std::memcpy(g_self + 0x74, &w, 2);
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004B2A20, 46, ZAttachGeomToBone_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004B2A20;
    lab::MockVT vt;
    vt.set(33, (void*)&M33);
    vt.set(34, (void*)&lab::MockU32<34>::fn);
    alignas(16) uint8_t self[0x90];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32();
        const uint16_t lo = static_cast<uint16_t>(a1);
        g_id = lo;
        const uint16_t other = static_cast<uint16_t>(c.rng.u32());
        switch (c.rng.below(6)) {
            case 0: std::memcpy(self + 0x72, &lo, 2); break;                                              // first matches only (unless random +0x74 matches)
            case 1: std::memcpy(self + 0x74, &lo, 2); break;                                              // second matches
            case 2: std::memcpy(self + 0x72, &lo, 2); std::memcpy(self + 0x74, &lo, 2); break;            // both
            case 3: std::memcpy(self + 0x72, &other, 2); std::memcpy(self + 0x74, &other, 2); break;      // the two words equal each other, not a1 (mostly)
            default: break;                                                                               // random: neither
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZAttachGeomToBone_Command(self, nullptr, a1, a2); });
    }
}
