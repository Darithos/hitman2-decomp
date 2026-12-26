// Differential test: ZInputActionGroup_GetActionValue (0x0040A900, __thiscall, no stack argument, plain RET). 0x00409AE0 (__thiscall, no stack arg) is mocked and returns a block pointer
// (the original reads [r+0x15], a pointer to an object whose vtable slot 31 takes one arg and returns a random AL). this+0x11 holds an enumerator (null in a quarter of the cases): slot 18 fills
// the 12-byte buffer; slot 20 is a NAKED EAX pass-through (returns its entry EAX = the vtable pointer unchanged / AL replaced / random) that logs a buffer checksum and refills the buffer
// (first dword zero a third of the time). Full EAX compared (upper bits = the last vf20 result or the 0x00409AE0 result, AL = the signed running maximum).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZInputActionGroup_GetActionValue.cpp"

namespace {
uint32_t __fastcall TA900_En18(void* self, void*, void* buf) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl TA900_H20(uint32_t eaxIn, void* self, void* buf) {
    uint32_t h = 0;
    for (int k = 0; k < 3; ++k) h = (h * 31u) ^ lab::get32(buf, 4 * k);
    lab::rec(20, self, h, eaxIn);
    const uint32_t z = lab::ret32();
    lab::put32(buf, 0, (z % 3 == 0) ? 0u : lab::ret32() | 1u);
    lab::put32(buf, 4, lab::ret32());
    lab::put32(buf, 8, lab::ret32());
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void TA900_M20() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call TA900_H20
                                            add  esp, 12
                                            ret  4 } }
uint32_t __fastcall TA900_Ob31(void* self, void*, uint32_t a) {
    lab::rec(31, self, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0040A900, 100, ZInputActionGroup_GetActionValue) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0040A900;
    lab::CallMocks cm;
    cm.mock(0x00409AE0, (void*)&lab::MockPtr<0x00409AE0>::fn);
    cm.sites({0x0040A90A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtEn, vtOb;
    vtEn.set(18, (void*)&TA900_En18);
    vtEn.set(20, (void*)&TA900_M20);
    vtOb.set(31, (void*)&TA900_Ob31);
    alignas(16) uint8_t self[0x40], en[0x40], blk[0x40], ob[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(en, sizeof en);
    sc.add(blk, sizeof blk);
    sc.add(ob, sizeof ob);
    lab::g_retPtrs = {blk};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, en, sizeof en);
        lab::putp(en, 0, vtEn.slot);
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, ob, sizeof ob);
        lab::putp(ob, 0, vtOb.slot);
        lab::putp(blk, 0x15, ob);
        lab::putp(self, 0x11, c.rng.below(4) == 0 ? nullptr : (void*)en);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZInputActionGroup_GetActionValue(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
