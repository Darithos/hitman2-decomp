// Differential test: FUN_005b71b0 (0x005B71B0, __thiscall (obj, off, mode), RET 0xC) against the original code: the stream object this+4 (fields +4 position, +8 end, random 32-bit values and small ones
// so both signed clamps run), obj == this+4 (85%) or not (-> the error path through the handler pointer global 0x006A8C88, reached through the .rdata constant 0x006643D4: a naked pass-through mock,
// ECX = this, EDX = the global's address, EAX = entry value; the null-handler INT3 is not driven, cov_waiver +0x63). mode in {0, 1, 2, 3, random}.
#include "lab.h"
#include "../../src/engine/FUN_005b71b0.cpp"

namespace {
uint32_t __cdecl H71b0(uint32_t eaxIn, uint32_t ecxIn, uint32_t edxIn) {
    lab::rec(0x6A8C88u, nullptr, eaxIn, ecxIn, edxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M71b0() {      // no stack args, ECX = this, EDX = the global's address, EAX = entry value
    __asm {
        push edx
        push ecx
        push eax
        call H71b0
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x005B71B0, 100, FUN_005b71b0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B71B0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (uint32_t)(uintptr_t)&M71b0);
        const uint32_t kind = c.rng.below(3);
        if (kind == 0) { lab::put32(self, 8, c.rng.below(200)); lab::put32(self, 0xC, c.rng.below(200)); }       // position 0..199, end 0..199
        else if (kind == 1) { lab::put32(self, 8, c.rng.below(50)); lab::put32(self, 0xC, c.rng.below(100) - 50u); }
        const uint32_t obj = c.rng.below(7) == 0 ? c.rng.u32() : (uint32_t)(uintptr_t)(self + 4);
        const uint32_t off = c.rng.below(3) == 0 ? c.rng.u32() : c.rng.below(150) - 50u;
        const uint32_t sel = c.rng.below(6);
        const uint32_t mode = sel < 3 ? sel : sel == 3 ? 3u : sel == 4 ? c.rng.u32() : c.rng.below(3);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj, off, mode); }, [&] { return h2::impl::FUN_005b71b0(self, nullptr, obj, off, mode); });
    }
}
