// Differential test: ZBoxPrimitive_vf210 (0x0044C180) against the original code. Lab v2.
//   * slot 62 (+0xF8, target 0x0043D610): NAKED pass-through, __thiscall RET 8 (2 stack args 0x10 and 0), logs ECX and both args, returns its ENTRY EAX (= the vtable pointer) half of the time;
//   * the direct call 0x00455290 (site 0x0044C191, __thiscall RET 0, a LEAKY callee: it returns the EAX it was entered with when its flag test fails) is a naked pass-through too;
//   * slot 128 (+0x200, targets 0x004552B0 / 0x0044D3B0 / 0x0044D5F0, all RET 0): the tail jump; naked pass-through with RET 0;
//   * two vtables alternate (different vtable pointers), so the full EAX comparison fails when any of the three preloads is missing.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoxPrimitive_vf210.cpp"

namespace {
uint32_t __cdecl H62(void* self, uint32_t eaxIn, uint32_t a0, uint32_t a1) {
    lab::rec(62u, self, a0, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock62() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H62
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl H0(unsigned tag, void* self, uint32_t eaxIn) {
    lab::rec(tag, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock455290() {
    __asm {
        push eax
        push ecx
        push 0x455290
        call H0
        add  esp, 12
        ret
    }
}
__declspec(naked) void Mock128() {
    __asm {
        push eax
        push ecx
        push 128
        call H0
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x0044C180, 33, ZBoxPrimitive_vf210) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044C180;
    lab::CallMocks cm;
    cm.mock(0x00455290, (void*)&Mock455290);
    cm.sites({0x0044C191});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(62, (void*)&Mock62);
    vtA.set(128, (void*)&Mock128);
    vtB.set(62, (void*)&Mock62);
    vtB.set(128, (void*)&Mock128);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, (i & 1) ? vtA.slot : vtB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBoxPrimitive_vf210(self, nullptr); });
    }
}
