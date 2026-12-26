// Differential test: ZScrollArea_vf156 (0x004C22E0) against the original code. Lab v2: the direct call 0x0043FF30 (__thiscall, three stack dwords) is mocked (arguments and order logged).
// Slot 211 is a NAKED EAX PASS-THROUGH mock: like a real callee that returns without writing EAX it sometimes returns its entry EAX unchanged, sometimes writes only AL, sometimes a
// full EAX. The original calls it with EAX = the vtable pointer (`mov eax,[esi]`), so the full-EAX comparison fails unless the reimplementation preloads the same EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollArea_vf156.cpp"

namespace {
uint32_t EaxMockBody(uint32_t slot, uint32_t nargs, void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::g_env.log.push_back(slot);
    lab::g_env.log.push_back(lab::u32Of(self));
    for (uint32_t i = 0; i < nargs; ++i) lab::g_env.log.push_back(a[i]);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
} // namespace
// __thiscall mock with NARGS stack dwords (RET RETBYTES) that calls the cdecl body with (ecx, eax, &args) and returns its result in EAX.
#define EAX_MOCK(NAME, SLOT, NARGS, RETBYTES)                                                                                           \
    namespace {                                                                                                                         \
    uint32_t __cdecl NAME##_H(void* self, uint32_t eaxIn, const uint32_t* a) { return EaxMockBody(SLOT, NARGS, self, eaxIn, a); }      \
    __declspec(naked) void NAME() {                                                                                                     \
        __asm lea edx, [esp + 4]                                                                                                        \
        __asm push edx                                                                                                                  \
        __asm push eax                                                                                                                  \
        __asm push ecx                                                                                                                  \
        __asm call NAME##_H                                                                                                             \
        __asm add esp, 12                                                                                                               \
        __asm ret RETBYTES                                                                                                              \
    }                                                                                                                                   \
    }

EAX_MOCK(M211, 211, 0, 0)

LAB_TEST(0x004C22E0, 39, ZScrollArea_vf156) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C22E0;
    lab::MockVT vt;
    vt.set(211, (void*)&M211);
    lab::CallMocks cm;
    cm.mock(0x0043FF30, (void*)&lab::MockU32<0x0043FF30, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004C22F4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZScrollArea_vf156(self, nullptr, a1, a2, a3); });
    }
}
