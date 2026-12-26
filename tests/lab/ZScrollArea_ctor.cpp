// Differential test: ZScrollArea_ctor (0x004C18C0) against the original code. Lab v2: the base constructor 0x004BEF40 (__thiscall, RET 12 = 3 stack dwords) is mocked;
// it logs `this`, the three arguments (order and values) and the fields the constructor stores (+0x00, +0xA4..+0xBC) as they are AT the call (so a store BEFORE the call
// shows up in the log), then scribbles over the whole object including all four bytes at +0xBC (so the post-state shows that only the single byte at +0xBC is cleared and
// that every other store comes AFTER the call), and returns a random value that the original ignores (it returns `this`).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollArea_ctor.cpp"

namespace {
uint32_t __fastcall ZScrollArea_ctor_BaseMock(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x004BEF40, self, a1, a2, a3);
    static const uint32_t kOff[] = {0x00, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC};
    for (uint32_t o : kOff) lab::g_env.log.push_back(lab::get32(self, o));       // the fields as they are AT the call
    for (uint32_t o = 0; o < 0xC8; o += 4) lab::put32(self, o, lab::ret32());    // the real base constructor writes its own vtable and fields; the derived stores must win
    return lab::ret32();                                                           // ignored by the original (it returns `this`)
}
} // namespace

LAB_TEST(0x004C18C0, 85, ZScrollArea_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x004C18C0;
    lab::CallMocks cm;
    cm.mock(0x004BEF40, (void*)&ZScrollArea_ctor_BaseMock);
    cm.sites({0x004C18D4});                                                  // the `call 0x004bef40` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x100];                                       // two different `this` objects: EAX must follow the pointer
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZScrollArea_ctor(self, nullptr, a1, a2, a3); });
    }
}
