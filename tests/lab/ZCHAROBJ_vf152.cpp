// Differential test: ZCHAROBJ_vf152 (0x004BB750) against the original code. The UTF-8 decoder 0x005B2410 is mocked (it advances the 4-byte local iterator and returns a code point or 0);
// the font object (this+0x120) has mocked slots 149 (returns a glyph record pointer) and 152 (kerning).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCHAROBJ_vf152.cpp"

namespace {
uint32_t __fastcall MDecode(void* self, void*) {                    // __thiscall, no stack args, plain RET
    uint32_t* it = (uint32_t*)self;
    lab::rec(0x005B2410, nullptr, *it);                             // the local's value (its address differs between the runs)
    const uint32_t r = lab::ret32();
    *it = lab::ret32();                                             // advance the iterator
    return (r & 3) == 0 ? 0u : (r | 1u);                            // end of string about a quarter of the time
}
} // namespace

LAB_TEST(0x004BB750, 124, ZCHAROBJ_vf152) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x004BB750;
    lab::MockVT fvt;
    fvt.set(149, (void*)&lab::MockPtr<149, uint32_t>::fn);
    fvt.set(152, (void*)&lab::MockU32<152, uint32_t, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x005B2410, (void*)&MDecode);
    cm.sites({0x004BB777});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x130];
    alignas(16) uint8_t font[0x40];
    alignas(16) uint8_t glyph[4][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(font, sizeof font);
    for (auto& g : glyph) sc.add(g, sizeof g);
    lab::g_retPtrs.clear();
    for (auto& g : glyph) lab::g_retPtrs.push_back(g);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, font, sizeof font);
        for (auto& g : glyph) lab::fill(c.rng, g, sizeof g);
        lab::putp(font, 0, fvt.slot);
        lab::putp(self, 0x120, font);
        const int32_t counts[] = {-3, 0, 1, 2, 3, 5, 9, 1, 2, 4};
        const int32_t count = (i % 3 == 0) ? (int32_t)(c.rng.u32() % 12) - 2 : counts[c.rng.u32() % 10];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, count); }, [&] { return h2::impl::ZCHAROBJ_vf152(self, nullptr, count); });
    }
    lab::g_retPtrs.clear();
}
