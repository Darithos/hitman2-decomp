// Differential test: ZLNKOBJ_vf140 (0x0047E090) against the original code. Lab v2: the direct call 0x006133E0 is mocked (tests/lab/callmock.h) by a NAKED mock with the real
// callee's behaviour on its early exit: it sometimes returns without writing EAX (passes the EAX it was entered with straight through) and otherwise returns a scripted
// value; it logs ECX and all five stack arguments (the float travels as raw bits). Slot 155 takes the object as its single stack argument. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf140.cpp"

namespace {
uint32_t __cdecl H6133E0(void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(0x006133E0, ecxv, a[0], a[1], a[2], a[3], a[4]);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                   // queue full: `cmp edx,4 ; je ret` -> EAX untouched
    return lab::ret32();                                       // entry stored: a pointer to it
}
__declspec(naked) void M6133E0() {                             // __thiscall, five stack arguments, RET 0x14
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H6133E0
        add  esp, 12
        ret  0x14
    }
}
} // namespace

LAB_TEST(0x0047E090, 81, ZLNKOBJ_vf140) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0047E090;
    lab::MockVT vt;
    vt.set(155, (void*)&lab::MockU32<155, void*>::fn);
    lab::CallMocks cm;
    cm.mock(0x006133E0, (void*)&M6133E0);
    cm.sites({0x0047E0D8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(obj, 0x64, lab::get32(obj, 0x60) + c.rng.below(5));      // small spans (also 0)
        const uint32_t scaleBits = lab::specialF32(c.rng);
        const uint32_t a3 = c.rng.u32();
        uint32_t a4 = c.rng.u32();
        if (c.rng.coin()) a4 &= ~0xFFu;                                                              // the low byte decides; junk above it is allowed
        const uint32_t a5 = c.rng.u32();
        void* const arg = (c.rng.below(8) == 0) ? nullptr : (void*)obj;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg, scaleBits, a3, a4, a5); },
                  [&] { return h2::impl::ZLNKOBJ_vf140(self, nullptr, arg, scaleBits, a3, a4, a5); });
    }
}
