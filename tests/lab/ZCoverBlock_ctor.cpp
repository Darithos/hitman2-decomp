// Differential test: ZCoverBlock_ctor (0x0050F340) against the original code. Lab v2: the base constructor 0x0050E850 (__thiscall, 3 stack args, RET 12) is mocked: it logs `this`, the
// three arguments (order and values) and the fields the constructor stores (dword +0x00, UNALIGNED dword +0x21) AS THEY ARE AT THE CALL (so a store before the call shows), then overwrites
// the WHOLE object with scripted bytes, so the post-state shows that the vtable and the +0x21 store come after the call, that the +0x21 store is exactly 4 bytes wide and that nothing else
// is written. The base ctor result is a full random value (the original ignores it and returns `this`): EAX is compared in all 32 bits, with two different `this` objects.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCoverBlock_ctor.cpp"

namespace {
uint32_t __fastcall CoverBlock_ctor_BaseMock(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x0050E850, self, a1, a2, a3);
    lab::g_env.log.push_back(lab::get32(self, 0x00));                  // the fields as they are AT the call (no store before it)
    lab::g_env.log.push_back(lab::get32(self, 0x21));
    for (size_t k = 0; k < 0x48; ++k) static_cast<uint8_t*>(self)[k] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0050F340, 44, ZCoverBlock_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x0050F340;
    lab::CallMocks cm;
    cm.mock(0x0050E850, (void*)&CoverBlock_ctor_BaseMock);
    cm.sites({0x0050F354});                                            // the `call 0x0050e850` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t objs[2][0x48];                                 // two different `this` objects: EAX must follow the pointer
    lab::Scene sc;
    sc.add(objs[0], sizeof objs[0]);
    sc.add(objs[1], sizeof objs[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, objs[0], sizeof objs[0]);
        lab::fill(c.rng, objs[1], sizeof objs[1]);
        void* const self = objs[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZCoverBlock_ctor(self, nullptr, a1, a2, a3); });
    }
}
