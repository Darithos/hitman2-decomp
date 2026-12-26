// Differential test: ZHitmanActionTriggerRemoteBomb_Execute (0x00526680, __thiscall, no stack argument, plain RET, x87 FILD/FSTP float conversions) against the original code.
// The owner's virtual slot 133 (`call [edx+0x214]`, five stack arguments: hm, 1, (float)hm[+0x60], (float)hm[+0x64], 1.0f; callee pops 20 bytes) is a NAKED EAX pass-through mock that logs ECX, all five
// arguments (the floats as raw bits) and the ENTRY EAX (= hm) and sometimes returns without writing EAX; 0x0047B880 (direct, ECX = the result, three stack arguments: 15.0f, 0x00528210, 0; RET 0xC) is a
// normal mock whose random full-EAX result becomes (r & 0xFFFFFF00) | 1 in the original (`mov al,1`). The two int fields take boundary values (0, -1, +-2^24+-1, INT_MIN/MAX) and random values, so the float
// rounding of FILD+FSTP is checked bit for bit; the host runs the test at FNLAB_PC=24/53/64.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHitmanActionTriggerRemoteBomb_Execute.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                                 // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                         // only AL written
        default: return lab::ret32();                                                          // all of EAX
    }
}
uint32_t __cdecl H5(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    lab::rec(id, self, a1, a2, a3, a4, a5, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M133() {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push eax
        push ecx
        push 133
        call H5
        add  esp, 32
        ret  20
    }
}
uint32_t IntVal(lab::Rng& r) {
    static const uint32_t k[] = {0u, 1u, 0xFFFFFFFFu, 0x01000000u, 0x01000001u, 0x01000003u, 0xFEFFFFFFu, 0xFEFFFFFDu, 0x7FFFFFFFu, 0x80000000u, 0x80000001u, 0x00FFFFFFu, 0x40000001u};
    const uint32_t x = r.u32();
    return (x & 1) ? r.u32() : k[(x >> 1) % (sizeof k / sizeof k[0])];
}
} // namespace

LAB_TEST(0x00526680, 62, ZHitmanActionTriggerRemoteBomb_Execute) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00526680;
    lab::CallMocks cm;
    cm.mock(0x0047B880, (void*)&lab::MockU32<0x0047B880, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005266B6});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(133, (void*)&M133);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t owner[0x40];
    alignas(16) uint8_t hm[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(hm, sizeof hm);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, hm, sizeof hm);
        lab::putp(owner, 0, vt.slot);
        lab::putp(self, 0x0C, owner);
        lab::putp(self, 0x10, hm);
        lab::put32(hm, 0x60, IntVal(c.rng));
        lab::put32(hm, 0x64, IntVal(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHitmanActionTriggerRemoteBomb_Execute(self, nullptr); });
    }
}
