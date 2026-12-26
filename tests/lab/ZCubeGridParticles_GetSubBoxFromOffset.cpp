// Differential test: ZCubeGridParticles_GetSubBoxFromOffset (0x00449510, __thiscall, four stack arguments, RET 0x10) against the original code. No calls, no globals. The box array (this+0x3C
// points at it; 8 boxes of 0x7C bytes, 1-based) has random 16-bit child fields in 0..8 (0 = ends the walk, in a fifth of the fields) at +4/+6/+8/+0xA/+0xC/+0xE; the start index is 0 or 1..8;
// each of dx / dy / dz is 0, +-1, a small positive / negative value, INT_MIN / INT_MAX or random (so the signed jle / jge pairs are driven both ways, including the all-zero exit that returns
// the box address). EAX compared in full (0 or the box pointer).
#include "lab.h"
#include "../../src/engine/ZCubeGridParticles_GetSubBoxFromOffset.cpp"

LAB_TEST(0x00449510, 112, ZCubeGridParticles_GetSubBoxFromOffset) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, int32_t, int32_t, int32_t);
    const Fn original = (Fn)0x00449510;
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t boxes[8][0x7C];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(boxes, sizeof boxes);
    auto comp = [&]() -> int32_t {
        switch (c.rng.below(8)) {
            case 0: case 1: return 0;
            case 2: return 1;
            case 3: return -1;
            case 4: return static_cast<int32_t>(c.rng.below(50)) + 1;
            case 5: return -static_cast<int32_t>(c.rng.below(50)) - 1;
            case 6: return c.rng.below(2) ? INT32_MIN : INT32_MAX;
            default: return static_cast<int32_t>(c.rng.u32());
        }
    };
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, boxes, sizeof boxes);
        lab::putp(self, 0x3C, boxes);
        for (int b = 0; b < 8; ++b)
            for (int off = 4; off <= 0xE; off += 2) {
                const uint16_t v = c.rng.below(5) == 0 ? 0 : static_cast<uint16_t>(1 + c.rng.below(8));
                std::memcpy(&boxes[b][off], &v, 2);
            }
        const uint32_t idx = c.rng.below(6) == 0 ? 0u : 1u + c.rng.below(8);
        const int32_t dx = comp(), dy = comp(), dz = comp();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx, dx, dy, dz); }, [&] { return h2::impl::ZCubeGridParticles_GetSubBoxFromOffset(self, nullptr, idx, dx, dy, dz); });
    }
}
