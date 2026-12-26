// Differential test: ZWinGfxHandler_ctor (0x004BBF90) against the original code. Lab v2: the base constructor 0x004B9010 (__thiscall, 3 stack args, RET 12) is mocked;
// the mock logs this + the three arguments and overwrites the WHOLE object (0xA0 bytes, size from the ClassInfo) with scripted dwords, so the order (base call first, then the
// vtable store) and the exact set of dwords the constructor itself writes (+0x00) show up in the post-state. The return value is `this`.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZWinGfxHandler_ctor.cpp"

namespace {
uint32_t __fastcall MockZWGH_4B9010(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x004B9010, self, a, b, c);
    for (size_t k = 0; k < 0xA0; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BBF90, 37, ZWinGfxHandler_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BBF90;
    lab::CallMocks cm;
    cm.mock(0x004B9010, (void*)&MockZWGH_4B9010);
    cm.sites({0x004BBFA4});                                                           // the `call 0x004b9010` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t obj[2][0xB0];                                                 // 0xA0 object + guard bytes that nobody may touch; two objects: EAX must follow ECX
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZWinGfxHandler_ctor(self, nullptr, a1, a2, a3); });
    }
}
