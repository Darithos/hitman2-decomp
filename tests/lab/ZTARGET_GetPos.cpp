// Differential test: ZTARGET_GetPos (0x0046FDA0, __thiscall, one stack argument, RET 4) against the original code. Only AL is written on both paths, so the original is called through
// lab::EaxThunk with a random entry EAX K (also passed as `entryEax`) and all 32 bits are compared: "no position" (first dword == 0x7FFFFFFF) -> EAX = K & 0xFFFFFF00; otherwise the three
// dwords at +0x25/+0x29/+0x2D are copied to `out` and EAX = (out & 0xFFFFFF00) | 1 (`mov eax,[esp+4]` loaded the out pointer). `out` is placed at varying byte offsets in its block so that
// the low byte of the pointer varies; the cases around the marker (0x7FFFFFFE, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF) are driven explicitly.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZTARGET_GetPos.cpp"

LAB_TEST(0x0046FDA0, 40, ZTARGET_GetPos) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x0046FDA0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t buf[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    static const uint32_t kMark[] = {0x7FFFFFFFu, 0x7FFFFFFEu, 0x80000000u, 0xFFFFFFFFu, 0u, 0x7FFFFFFFu};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        if (i % 3 != 0) lab::put32(self, 0x25, kMark[c.rng.below(6)]);
        void* const out = buf + c.rng.below(0x20);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::ZTARGET_GetPos(self, k, out); });
    }
}
