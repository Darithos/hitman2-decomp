// Differential test: ZScrollArea_vf048 (0x004C20B0) against the original code. Lab v2: the direct call 0x004BF610 (__thiscall, one stack arg) is mocked.
// The virtual calls: slot 206 (result ignored), slots 207 / 208 (their result is the function's EAX). The 207 / 208 mocks are NAKED EAX PASS-THROUGH mocks: like a real callee that
// returns without writing EAX they sometimes return their entry EAX unchanged, sometimes write only AL, sometimes a full EAX. The original calls them with EAX = the vtable pointer
// (`mov eax,[esi]`), so the full-EAX comparison fails unless the reimplementation preloads the same EAX. The flag argument has random upper bytes; only its low byte is tested.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollArea_vf048.cpp"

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

EAX_MOCK(M207, 207, 0, 0)
EAX_MOCK(M208, 208, 0, 0)

LAB_TEST(0x004C20B0, 54, ZScrollArea_vf048) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C20B0;
    lab::MockVT vt;
    vt.set(206, (void*)&lab::MockU32<206>::fn);
    vt.set(207, (void*)&M207);
    vt.set(208, (void*)&M208);
    lab::CallMocks cm;
    cm.mock(0x004BF610, (void*)&lab::MockU32<0x004BF610, uint32_t>::fn);
    cm.sites({0x004C20B5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        uint32_t flag = c.rng.u32();
        switch (c.rng.below(3)) {
            case 0: flag &= 0xFFFFFF00u; break;          // low byte zero, upper bytes random: still "false"
            case 1: flag = (flag & 0xFFFFFF00u) | (1u + c.rng.below(255)); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::ZScrollArea_vf048(self, nullptr, flag); });
    }
}
