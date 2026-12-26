// Differential test: ZLNKOBJ_vf162 (0x0047CAE0) against the original code: `mov ecx,[ecx+8]; jmp 0x005BCCA0` (tail call, E9 site 0x0047CAE3).
//   0x005BCCA0 is mocked (the jmp site is rewritten to the mock): __thiscall, ECX = this->0x8, 2 stack arguments (a1, out). The mock logs ECX and both arguments, WRITES three scripted
//   dwords through `out` (like the real callee's copy of 3 dwords) and returns a random full EAX or `out`; the post-state shows whether `out` reached the callee, the return value
//   whether the callee's EAX is passed on unchanged. All 32 bits of EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf162.cpp"

namespace {
uint32_t __fastcall M5BCCA0(void* self, void*, uint32_t a1, uint32_t out) {
    lab::rec(0x005BCCA0, self, a1, out);
    uint8_t* p = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(out));
    lab::put32(p, 0, lab::ret32());
    lab::put32(p, 4, lab::ret32());
    lab::put32(p, 8, lab::ret32());
    const uint32_t r = lab::ret32();
    return (r & 1) ? out : r;
}
} // namespace

LAB_TEST(0x0047CAE0, 8, ZLNKOBJ_vf162) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0047CAE0;
    lab::CallMocks cm;
    cm.mock(0x005BCCA0, (void*)&M5BCCA0);
    cm.sites({0x0047CAE3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        const uint32_t a1 = (i & 7) == 0 ? 0xFFFFFFFFu : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, out); }, [&] { return h2::impl::ZLNKOBJ_vf162(self, nullptr, a1, out); });
    }
}
