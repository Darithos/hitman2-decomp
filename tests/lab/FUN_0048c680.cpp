// Differential test: FUN_0048c680 (0x0048C680) against the original code. __thiscall, plain RET, no stack argument. Direct callee 0x004FDD40 (site 0x0048C684, ECX = this) is mocked to return
// the lookup object (a block of this test) or 0 (a quarter of the cases: the early `ret` with EAX = 0). The object's vtable slot 115 (byte offset 0x1CC, ONE stack argument 0x0800001A, RET 4) and the
// two handlers 0x0048C6D0 (site 0x0048C6A5) / 0x004FDE50 (site 0x0048C6B4), ONE stack argument each, are NAKED pass-through mocks that sometimes return their ENTRY EAX unchanged or only AL
// replaced (the slot mock drives AL = 0 and AL != 0 both): the full EAX and the byte store this+0x89 are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0048c680.cpp"

namespace {
uint8_t* g_f48c680_obj = nullptr;
uint32_t __fastcall F48C680_M4FDD40(void* ecxv, void*) {
    lab::rec(0x004FDD40, ecxv);
    return (lab::ret32() % 4 == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_f48c680_obj));
}
uint32_t __cdecl F48C680_H(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t arg) {
    lab::rec(id, ecxv, arg);
    const uint32_t r = lab::ret32();
    if (id == 115) {                                                // the yes/no question: AL zero / non-zero both driven
        switch (r % 5) {
            case 0: return eaxIn;
            case 1: return eaxIn & 0xFFFFFF00u;
            case 2: return (eaxIn & 0xFFFFFF00u) | 1u;
            case 3: return lab::ret32() | 1u;
            default: return lab::ret32() & 0xFFFFFF00u;
        }
    }
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void F48C680_MSlot() { __asm { push dword ptr [esp + 4]
                                                 push 115
                                                 push eax
                                                 push ecx
                                                 call F48C680_H
                                                 add  esp, 16
                                                 ret  4 } }
__declspec(naked) void F48C680_MD() { __asm { push dword ptr [esp + 4]
                                              push 0x0048C6D0
                                              push eax
                                              push ecx
                                              call F48C680_H
                                              add  esp, 16
                                              ret  4 } }
__declspec(naked) void F48C680_ME() { __asm { push dword ptr [esp + 4]
                                              push 0x004FDE50
                                              push eax
                                              push ecx
                                              call F48C680_H
                                              add  esp, 16
                                              ret  4 } }
} // namespace

LAB_TEST(0x0048C680, 67, FUN_0048c680) {
    typedef uint32_t(__fastcall * Fn)(void*);                      // `this` in ECX; nothing else
    const Fn original = (Fn)0x0048C680;
    lab::CallMocks cm;
    cm.mock(0x004FDD40, (void*)&F48C680_M4FDD40);
    cm.mock(0x0048C6D0, (void*)&F48C680_MD);
    cm.mock(0x004FDE50, (void*)&F48C680_ME);
    cm.sites({0x0048C684, 0x0048C6A5, 0x0048C6B4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(115, (void*)&F48C680_MSlot);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    g_f48c680_obj = obj;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0048c680(self, nullptr); });
    }
}
