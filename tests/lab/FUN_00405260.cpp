// Differential test: FUN_00405260 (0x00405260, __thiscall, one value, RET 4): the setter at this+e8. Drives unchanged / changed, the object at sys+0x189C null and non-null. Mocks: 0x00405780
// (thiscall, 2 stack args, result ignored) and the vf58 slot of the object (naked, logs the entry EAX and sometimes returns it untouched). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00405260.cpp"

namespace {
uint32_t __cdecl H58(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t c2) {
    lab::rec(58, self, a, b, c2, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M58() { __asm { push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push ecx
                                       push eax
                                       call H58
                                       add  esp, 20
                                       ret  12 } }
} // namespace

LAB_TEST(0x00405260, 72, FUN_00405260) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00405260;
    lab::CallMocks cm;
    cm.mock(0x00405780, (void*)&lab::MockVoid<0x00405780, uint32_t, uint32_t>::fn);
    cm.sites({0x0040527D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT ovt;
    ovt.set(58, (void*)&M58);
    alignas(16) uint8_t self[0x100], obj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, ovt.slot);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x189C, (c.rng.below(4) == 0) ? nullptr : (void*)obj);
        uint32_t v = c.rng.u32();
        if (c.rng.below(4) == 0) v = lab::get32(self, 0xe8);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_00405260(self, nullptr, v); });
    }
}
