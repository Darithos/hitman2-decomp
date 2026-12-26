// Differential test: ZScrollbar_ctor (0x004BFD30) against the original code. Lab v2: the base constructor 0x004BEF40 (__thiscall, RET 12 = 3 stack dwords)
// is mocked; it logs `this`, the three arguments (order and values) and every dword/byte the constructor stores, as they are AT the call (so no store may come BEFORE the call),
// then scribbles over all of them (and over the bytes that border the byte store at +0xC8), so the post-state shows that the stores come AFTER it, have exactly the right
// width, and that nothing else is written. The result of the base constructor is ignored by the original (it returns `this`): the full EAX is compared against a random `this`.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollbar_ctor.cpp"

namespace {
const uint32_t kOffs[] = {0x00, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC, 0xC0, 0xC4, 0xC8, 0xCC};
uint32_t __fastcall ZScrollbar_ctor_BaseMock(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x004BEF40, self, a1, a2, a3);
    for (uint32_t o : kOffs) lab::g_env.log.push_back(lab::get32(self, o));       // the fields as they are AT the call (no store before it)
    for (uint32_t o : kOffs) lab::put32(self, o, lab::ret32());                   // the real base constructor writes its own vtable and the fields around
    return lab::ret32();                                                           // ignored by the original (it returns `this`)
}
}

LAB_TEST(0x004BFD30, 103, ZScrollbar_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x004BFD30;
    lab::CallMocks cm;
    cm.mock(0x004BEF40, (void*)&ZScrollbar_ctor_BaseMock);
    cm.sites({0x004BFD44});                                            // the `call 0x004bef40` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0xD8];                                  // two different `this` objects (the class is 0xC9 bytes): EAX must follow the pointer
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZScrollbar_ctor(self, nullptr, a1, a2, a3); });
    }
}
