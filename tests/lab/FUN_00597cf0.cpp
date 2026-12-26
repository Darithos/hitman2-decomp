// Differential test: FUN_00597cf0 (0x00597CF0, thiscall, RET 4) against the original code. The ten direct calls are mocked, every callee a __thiscall with ONE stack argument and RET 4 (read from
// their asm: 0x42BE80, 0x42BDC0, 0x42BE00, 0x5987A0, 0x598400). Each mock is a naked pass-through that sometimes returns its ENTRY EAX unchanged, so the EAX preload of calls 5..10 matters.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00597cf0.cpp"

namespace {
uint32_t Hx(uint32_t addr, void* ecxv, uint32_t a, uint32_t eaxIn) {
    lab::rec(addr, ecxv, a);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
uint32_t __cdecl H_42BE80(void* e, uint32_t a, uint32_t x) { return Hx(0x0042BE80, e, a, x); }
uint32_t __cdecl H_42BDC0(void* e, uint32_t a, uint32_t x) { return Hx(0x0042BDC0, e, a, x); }
uint32_t __cdecl H_42BE00(void* e, uint32_t a, uint32_t x) { return Hx(0x0042BE00, e, a, x); }
uint32_t __cdecl H_5987A0(void* e, uint32_t a, uint32_t x) { return Hx(0x005987A0, e, a, x); }
uint32_t __cdecl H_598400(void* e, uint32_t a, uint32_t x) { return Hx(0x00598400, e, a, x); }
__declspec(naked) void M_42BE80() { __asm { push eax
                                          push dword ptr [esp + 8]
                                          push ecx
                                          call H_42BE80
                                          add  esp, 12
                                          ret  4 } }
__declspec(naked) void M_42BDC0() { __asm { push eax
                                          push dword ptr [esp + 8]
                                          push ecx
                                          call H_42BDC0
                                          add  esp, 12
                                          ret  4 } }
__declspec(naked) void M_42BE00() { __asm { push eax
                                          push dword ptr [esp + 8]
                                          push ecx
                                          call H_42BE00
                                          add  esp, 12
                                          ret  4 } }
__declspec(naked) void M_5987A0() { __asm { push eax
                                          push dword ptr [esp + 8]
                                          push ecx
                                          call H_5987A0
                                          add  esp, 12
                                          ret  4 } }
__declspec(naked) void M_598400() { __asm { push eax
                                          push dword ptr [esp + 8]
                                          push ecx
                                          call H_598400
                                          add  esp, 12
                                          ret  4 } }
} // namespace

LAB_TEST(0x00597CF0, 121, FUN_00597cf0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00597CF0;
    lab::CallMocks cm;
    cm.mock(0x0042BE80, (void*)&M_42BE80);
    cm.mock(0x0042BDC0, (void*)&M_42BDC0);
    cm.mock(0x0042BE00, (void*)&M_42BE00);
    cm.mock(0x005987A0, (void*)&M_5987A0);
    cm.mock(0x00598400, (void*)&M_598400);
    cm.sites({0x00597CFB, 0x00597D06, 0x00597D13, 0x00597D1E, 0x00597D29, 0x00597D34, 0x00597D3F, 0x00597D48, 0x00597D51, 0x00597D5D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00597cf0(self, nullptr, stream); });
    }
}
