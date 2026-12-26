// Differential test: ZLoadGame_GetPtrAndSkip (0x0042BA50) against the original code.
#include "lab.h"
#include "../../src/game/ZLoadGame_GetPtrAndSkip.cpp"

LAB_TEST(0x0042BA50, 37, ZLoadGame_GetPtrAndSkip) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);       // EAX = the new cursor (buf->+0x0C after the add), compared in full
    const Fn original = (Fn)0x0042BA50;
    alignas(16) uint8_t obj[0x40], buf[0x40], buf2[0x40], cell[8];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(buf, sizeof buf);
    sc.add(buf2, sizeof buf2);
    sc.add(cell, sizeof cell);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, buf2, sizeof buf2);
        lab::fill(c.rng, cell, sizeof cell);
        lab::putp(obj, 0x0C, buf);
        void* out = cell;
        switch (c.rng.below(6)) {
            case 0: out = buf + 0x0C; break;                                   // *out overwrites the cursor base itself
            case 1:                                                            // *out overwrites this->+0x0C: make the new value a valid pointer
                out = obj + 0x0C;
                lab::put32(buf, 0x0C, (uint32_t)(uintptr_t)buf2 - lab::get32(buf, 0x04));
                break;
            default: break;
        }
        const uint32_t n = c.rng.below(4) == 0 ? 0xFFFFFFF0u + c.rng.below(16) : c.rng.u32();
        sc.save();
        const uint32_t eo = lab::Orig(c, [&] { return original(obj, out, n); });
        sc.keepOrig();
        const uint32_t em = h2::impl::ZLoadGame_GetPtrAndSkip(obj, nullptr, out, n);
        c.eq32(eo, em, "return (EAX = new cursor)");
        sc.compare(c, "post-state");
    }
}
