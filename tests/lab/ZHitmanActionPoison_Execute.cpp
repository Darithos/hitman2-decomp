// Differential test: ZHitmanActionPoison_Execute (0x00522470, __thiscall, no stack argument, plain RET) against the original code.
// The hitman object at this+8 has a mock vtable: slot 115 (`call [eax+0x1CC]`, one stack argument 0x2003E8, RET 4) and slot 135 (`call [edx+0x21C]`, two stack arguments, RET 8) are NAKED EAX
// pass-through mocks that log ECX, the arguments and the ENTRY EAX and sometimes return without writing EAX / only AL (slot 115's AL is tested: a missing preload thunk shows up). The slot-135 result
// is the receiver ECX of the two 0x0047B880 calls (direct, __thiscall, three stack arguments, RET 0xC; mocked, result random in full): it must point at nothing real, the mock never dereferences
// it. The original's `mov al,1` keeps bits 8..31 of the second call's EAX: the full EAX is compared. The byte hm[+0x115F] is the output.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHitmanActionPoison_Execute.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;                                                                 // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                         // only AL written (can be 0)
        case 2: return lab::ret32() & 0xFFFFFF00u;                                             // AL = 0
        default: return lab::ret32();                                                          // all of EAX
    }
}
uint32_t __cdecl H1(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(id, self, a1, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M115() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        push 115
                                        call H1
                                        add  esp, 16
                                        ret  4 } }
uint32_t __cdecl H2(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(id, self, a1, a2, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M135() { __asm { push dword ptr [esp + 8]
                                        push dword ptr [esp + 8]
                                        push eax
                                        push ecx
                                        push 135
                                        call H2
                                        add  esp, 20
                                        ret  8 } }
} // namespace

LAB_TEST(0x00522470, 94, ZHitmanActionPoison_Execute) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00522470;
    lab::MockVT vt;
    vt.set(115, (void*)&M115);
    vt.set(135, (void*)&M135);
    lab::CallMocks cm;
    cm.mock(0x0047B880, (void*)&lab::MockU32<0x0047B880, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005224B2, 0x005224C5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t hm[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(hm, sizeof hm);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, hm, sizeof hm);
        lab::putp(hm, 0, vt.slot);
        lab::putp(self, 0x08, hm);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHitmanActionPoison_Execute(self, nullptr); });
    }
}
