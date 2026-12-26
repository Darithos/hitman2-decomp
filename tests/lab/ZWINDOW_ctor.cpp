// Differential test: ZWINDOW_ctor (0x004C3F40) against the original code. Lab v2: the call 0x004B9010 (__thiscall, RET 12 = three stack dwords) is mocked. It logs `this` and the
// three arguments, then scribbles over the whole object (this+0 .. this+0x6F, including the vtable dword and this+0x60), so the post-state shows that ZWINDOW's own two stores
// (vtable = 0x00652108, this+0x60 = 0) come AFTER the call, and nothing else of the object is touched. The mock result is random: EAX must still be `this`.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINDOW_ctor.cpp"

namespace {
uint32_t __fastcall ZWINDOW_ctor_Mock(void* self, void*, uint32_t a, uint32_t b, uint32_t c3) {
    lab::rec(0x004B9010, self, a, b, c3);
    for (uint32_t off = 0; off < 0x70; off += 4) lab::put32(self, off, lab::ret32());
    return lab::ret32();                                                      // ignored by the original (it returns `this`)
}
}

LAB_TEST(0x004C3F40, 44, ZWINDOW_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x004C3F40;
    lab::CallMocks cm;
    cm.mock(0x004B9010, (void*)&ZWINDOW_ctor_Mock);
    cm.sites({0x004C3F54});                                                   // the `call 0x004b9010` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x80];                                         // two different `this` objects: EAX must follow the pointer
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZWINDOW_ctor(self, nullptr, a1, a2, a3); });
    }
}
