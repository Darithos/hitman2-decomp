// Differential test: FUN_005b1360 (0x005B1360) against the original code. __thiscall, plain RET. Calls: the direct call 0x005B0620 (thiscall, RET 8) is mocked at its site; the embedded
// object at this+0x4008 gets a mock vtable whose slot 3 is a NAKED pass-through: it logs ECX and the entry EAX (which must be the vtable pointer, so a missing preload shows up in
// the log) and returns either that entry EAX unchanged or a scripted value. EAX is compared in full; this+0x4004 is the output field.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b1360.cpp"

namespace {
uint32_t __cdecl H3(void* ecxv, uint32_t eaxIn) {
    lab::rec(3, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M3() {               // __thiscall, no stack argument: returns H3(ecx, eax)
    __asm {
        push eax
        push ecx
        call H3
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005B1360, 47, FUN_005b1360) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B1360;
    lab::CallMocks cm;
    cm.mock(0x005B0620, (void*)&lab::MockU32<0x005B0620, uint32_t, uint32_t>::fn);
    cm.sites({0x005B1370});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT svt;
    svt.set(3, (void*)&M3);
    static uint8_t self[0x4100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    lab::fill(c.rng, self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self + 0x3FF0, 0x110);
        lab::fill(c.rng, self, 0x20);
        lab::putp(self, 0x4008, svt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b1360(self, nullptr); });
    }
}
