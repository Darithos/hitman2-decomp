// Differential test: ZAllocMany_vf188 (0x0042C410) against the original code.
#include "lab.h"
#include "../../src/engine/ZAllocMany_vf188.cpp"

LAB_TEST(0x0042C410, 20, ZAllocMany_vf188) {
    typedef void*(__thiscall * Fn)(void*);                             // EAX = this + 0x1C
    const Fn original = (Fn)0x0042C410;
    lab::Twin<0x30> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        void* const ro = lab::Orig(c, [&] { return original(t.a); });
        void* const rm = h2::impl::ZAllocMany_vf188(t.b, nullptr);
        c.eq32((uint32_t)((uint8_t*)ro - (uint8_t*)t.a), (uint32_t)((uint8_t*)rm - (uint8_t*)t.b), "returns this+0x1C");   // pointer into the twin buffer: compare the offset
        c.same(t, "post-state");
    }
}
