// Differential test: FUN_005277a0 (0x005277A0) against the original code. Slot 135 of the object at this+8 (2 stack arguments, RET 8) and the direct callee 0x0047B880 (__thiscall,
// RET 0xC, 3 stack arguments) are NAKED EAX pass-through mocks that log ECX, their entry EAX and their arguments, and sometimes return without writing EAX, sometimes only AL,
// sometimes all of EAX. The slot-135 result is stored at this+0x24 and becomes the receiver of the direct call (so it must point nowhere real: the mock never dereferences it); the
// original's `mov al,1` keeps bits 8..31 of the callee's EAX: the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005277a0.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H135(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(135, self, a, b, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M135() { __asm { push dword ptr [esp + 8]
                                        push dword ptr [esp + 8]
                                        push ecx
                                        push eax
                                        call H135
                                        add  esp, 16
                                        ret  8 } }
uint32_t __cdecl H47(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x0047B880, self, a, b, d, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M47() { __asm { push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push ecx
                                       push eax
                                       call H47
                                       add  esp, 20
                                       ret  12 } }
} // namespace

LAB_TEST(0x005277A0, 46, FUN_005277a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005277A0;
    lab::MockVT vt;
    vt.set(135, (void*)&M135);
    lab::CallMocks cm;
    cm.mock(0x0047B880, (void*)&M47);
    cm.sites({0x005277C5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x08, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005277a0(self, nullptr); });
    }
}
