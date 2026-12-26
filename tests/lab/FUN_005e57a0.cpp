// Differential test: FUN_005e57a0 (0x005E57A0) against the original code. __thiscall, one stack argument (the stream), RET 4. The stream is a mock object: slots 16 (0x40), 12 (0x30), 11 (0x2C),
// each popping one argument. EAX is the result of the last call: slot 12 (flag 0/1 argument) when this+0x24 == 0, else 0x005E5AA0 (thiscall on the sub-object, 1 argument, RET 4; mocked at
// 0x005E57F9). Slot 12 and 0x005E5AA0 are NAKED pass-through mocks (return their entry EAX / AL-patched / random), so a lost EAX chain (the flag, then the previous result) fails.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e57a0.cpp"

namespace {
alignas(16) uint8_t k57a0_self[0x40], k57a0_stream[0x20], k57a0_sub[0x20];
lab::MockVT k57a0_vt;
uint32_t k57a0_res(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
int k57a0_n12 = 0;   // the third slot-12 call is the flag call whose entry EAX reaches the caller; at the first two the EAX is not observable
uint32_t __cdecl k57a0_H12(uint32_t eaxIn, void* ecxIn, uint32_t a) { const bool last = ++k57a0_n12 == 3; lab::rec(12, ecxIn, last ? eaxIn : 0u, a); return k57a0_res(eaxIn); }
uint32_t __cdecl k57a0_HSub(uint32_t eaxIn, void* ecxIn, uint32_t a) { lab::rec(0x005E5AA0, ecxIn, eaxIn, a); return k57a0_res(eaxIn); }
__declspec(naked) void k57a0_Slot12() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call k57a0_H12
                                               add  esp, 12
                                               ret  4 } }
__declspec(naked) void k57a0_Sub() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call k57a0_HSub
                                            add  esp, 12
                                            ret  4 } }
} // namespace

LAB_TEST(0x005E57A0, 99, FUN_005e57a0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x005E57A0;
    k57a0_vt.set(16, (void*)&lab::MockU32<16, uint32_t>::fn);
    k57a0_vt.set(12, (void*)&k57a0_Slot12);
    k57a0_vt.set(11, (void*)&lab::MockU32<11, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x005E5AA0, (void*)&k57a0_Sub);
    cm.sites({0x005E57F9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(k57a0_self, sizeof k57a0_self);
    sc.add(k57a0_stream, sizeof k57a0_stream);
    sc.add(k57a0_sub, sizeof k57a0_sub);

    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, k57a0_self, sizeof k57a0_self);
        lab::fill(c.rng, k57a0_stream, sizeof k57a0_stream);
        lab::fill(c.rng, k57a0_sub, sizeof k57a0_sub);
        lab::putp(k57a0_stream, 0, k57a0_vt.slot);
        lab::putp(k57a0_self, 0x24, (c.rng.u32() % 3 == 0) ? nullptr : (void*)k57a0_sub);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { k57a0_n12 = 0; return original(k57a0_self, nullptr, k57a0_stream); },
                  [&] { k57a0_n12 = 0; return h2::impl::FUN_005e57a0(k57a0_self, nullptr, k57a0_stream); });
    }
}
