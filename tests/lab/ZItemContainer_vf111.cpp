// Differential test: ZItemContainer_vf111 (0x00478E70) against the original code. The direct call 0x004735B0 is mocked (callmock.h); the argument
// object's virtual slot 115 is a vtable mock whose result is EAX of the function.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemContainer_vf111.cpp"

static lab::MockVT* g_vtB = nullptr;

// Base-class part: the mock swaps the argument object's vtable pointer half of the time; the original loads it only after the call returned.
static uint32_t __fastcall M004735B0(void* self, void*, void* obj) {
    lab::rec(0x004735B0, self, obj);
    if (lab::ret32() & 1) lab::putp(obj, 0, g_vtB->slot);
    return lab::ret32();
}

LAB_TEST(0x00478E70, 30, ZItemContainer_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00478E70;
    lab::MockVT vtA, vtB;
    g_vtB = &vtB;
    vtA.set(115, (void*)&lab::MockU32<115, uint32_t>::fn);                       // obj.vf115(0x1007DA): 1 stack arg
    vtB.set(115, (void*)&lab::MockU32<0x173, uint32_t>::fn);                     // the other vtable logs a different slot id
    lab::CallMocks cm;
    cm.mock(0x004735B0, (void*)&M004735B0);
    cm.sites({0x00478E76});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vtA.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); },
                  [&] { return h2::impl::ZItemContainer_vf111(self, nullptr, obj); });
    }
}
