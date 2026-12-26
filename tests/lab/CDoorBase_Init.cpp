// Differential test: CDoorBase_Init (0x004CDAB0) against the original code. Three direct callees are mocked at their call sites (0x004CDAB9 0x004CC9E0 RET 4, 0x004CDAC1 0x004CD6F0 RET 4,
// 0x004CDAC8 0x005C1330 no stack argument, ECX = the argument object): each logs ECX and its argument. Slot 11 (RET 4) is a NAKED mock that logs ECX, its stack argument and the entry EAX
// (= the 0x005C1330 result) and sometimes returns without writing EAX, sometimes only AL, sometimes all of EAX: the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CDoorBase_Init.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(11, self, a, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M11() {                 // __thiscall, one stack argument popped (RET 4)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004CDAB0, 42, CDoorBase_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004CDAB0;
    lab::CallMocks cm;
    cm.mock(0x004CC9E0, (void*)&lab::MockU32<0x004CC9E0, uint32_t>::fn);
    cm.mock(0x004CD6F0, (void*)&lab::MockU32<0x004CD6F0, uint32_t>::fn);
    cm.mock(0x005C1330, (void*)&lab::MockU32<0x005C1330>::fn);
    cm.sites({0x004CDAB9, 0x004CDAC1, 0x004CDAC8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(11, (void*)&M11);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t rec[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = (uint32_t)(uintptr_t)rec;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::CDoorBase_Init(self, nullptr, a1); });
    }
}
