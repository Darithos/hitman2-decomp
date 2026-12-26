// Differential test: FUN_00591d40 (0x00591D40) against the original code. __thiscall, two stack arguments, RET 8. Ring-buffer append: fields this[0] (base), this[4] (write pointer), this[8]
// (capacity), this[0xC] (count). The buffer is one arena block; base / write pointer / capacity / count are set so that the normal path (with and without the wrap `sar 3` branch), the full path
// (count >= cap, including equality) and negative values (signed compare) are all driven. The callee 0x00591DD0 (__thiscall, 1 stack arg = this+4, RET 4; mocked at 0x00591D97) is a NAKED EAX
// pass-through that logs ECX, the entry EAX (= this+4) and its argument; the function's EAX is its result in full (full path) or the entry address (normal path).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00591d40.cpp"

namespace {
uint32_t __cdecl sri91d40_H(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(0x00591DD0, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void sri91d40_M() { __asm { push dword ptr [esp + 4]
                                             push ecx
                                             push eax
                                             call sri91d40_H
                                             add  esp, 12
                                             ret  4 } }
} // namespace

LAB_TEST(0x00591D40, 96, FUN_00591d40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00591D40;
    lab::CallMocks cm;
    cm.mock(0x00591DD0, (void*)&sri91d40_M);
    cm.sites({0x00591D97});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t buf[0x800];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    const uint32_t B = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf));
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        const uint32_t cap = c.rng.below(10);
        uint32_t count = c.rng.below(10);
        const int mode = static_cast<int>(c.rng.below(6));
        if (mode == 0) count = cap;                                   // equality: full path
        else if (mode == 1) count = cap + c.rng.below(3);             // full path
        else if (mode == 2 && cap > 0) count = cap - 1;               // last free slot
        uint32_t base = B + 0x200 + 8 * c.rng.below(40);              // [this+0]
        uint32_t wp = B + 0x80 + 8 * c.rng.below(60);                 // [this+4]
        if (c.rng.below(3) == 0) { base = B + 0x300; wp = B + 0x40; }    // write pointer below the end of the ring: no wrap
        lab::put32(self, 0x00, base);
        lab::put32(self, 0x04, wp);
        lab::put32(self, 0x08, cap);
        lab::put32(self, 0x0C, count);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00591d40(self, nullptr, a1, a2); });
    }
}
