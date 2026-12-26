// Differential test: ZCONTROL_vf190 (0x004BF6D0) against the original code. Global fixture 0x006A8C64 (g_pSysInterface, sysif.h). The direct call 0x00424330 (GeomRefToPtr, ECX = the engine block,
// 1 argument) is mocked at its four sites and returns null, `this`, or one of two objects (flag byte +0x6C with bit 1 set / clear / random). Slot 190 (RET 4) of `this` and of the objects is a NAKED
// pass-through (0 / its ENTRY EAX / a random non-zero value): for a1 = 0 the original's entry EAX alternates between the vtable pointer and 0 per call (see the header), and for the tail jump
// it is the object pointer: the reimplementation must preload them. The log shows ECX and the argument (the original overwrites its own stack argument with 1..4 for the tail jump).
// Selector a1: 0..4 (every jump-table target), 5, 0xFFFFFFFF, random. Full 32-bit EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZCONTROL_vf190.cpp"

namespace {
uint32_t __cdecl H190(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(190u, self, a);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 0;
        case 1: return eaxIn;
        default: return lab::ret32() | 1;
    }
}
__declspec(naked) void M190() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H190
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004BF6D0, 331, ZCONTROL_vf190) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BF6D0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x004BF735, 0x004BF76B, 0x004BF7A4, 0x004BF7E9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtS, vtA, vtB;
    vtS.set(190, (void*)&M190);
    vtA.set(190, (void*)&M190);
    vtB.set(190, (void*)&M190);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objA[0x100];
    alignas(16) uint8_t objB[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    static const uint32_t sels[] = {0, 1, 2, 3, 4, 5, 6, 0xFFFFFFFFu, 0x80000000u};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(self, 0, vtS.slot);
        lab::putp(objA, 0, vtA.slot);
        lab::putp(objB, 0, vtB.slot);
        const uint32_t m = c.rng.below(3);                              // flag byte of the objects: bit 1 set / clear / random
        if (m == 0) { objA[0x6C] |= 2; objB[0x6C] |= 2; }
        else if (m == 1) { objA[0x6C] &= (uint8_t)~2u; objB[0x6C] &= (uint8_t)~2u; }
        else if (c.rng.below(2)) objA[0x6C] |= 2;
        lab::g_retPtrs = {nullptr, self, objA, objB, objA, objB};
        const uint32_t a1 = (i % 5 == 4) ? c.rng.u32() : sels[c.rng.below(sizeof sels / sizeof sels[0])];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZCONTROL_vf190(self, nullptr, a1); });
    }
    lab::g_retPtrs.clear();
}
