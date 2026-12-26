// Differential test: FUN_00402950 (0x00402950, __thiscall, no stack argument, plain RET via a tail jump) against the original code. Six mocked call sites (the original's private image is
// patched; the reimplementation resolves the same addresses): 0x00402A50 (this, no args), 0x00402E90 (__fastcall this, EDX = 0x4029A0), 0x00402F30 (ECX = [[this]+0xC]), the IAT slot
// 0x0063B188 (GetCurrentThread: a __stdcall mock, patched in and restored; the real API never runs), 0x00403340 (__fastcall ECX = handle, EDX = [this+4], one stack argument 0x14, RET 4: a
// NAKED pass-through logging its entry EAX = the handle), 0x00403060 (ECX = [[this]+0xC], EDX = 8, plain RET: a NAKED pass-through logging its entry EAX) and the TAIL JUMP target 0x00402C70
// (E9 site; a NAKED pass-through logging its entry EAX and returning to the caller of the function). The pass-through mocks return the entry EAX unchanged / AL-patched / random, so the
// full EAX chain handle -> 0x403340 -> 0x403060 -> 0x402C70 is compared. ECX / EDX of the mocks that the real callees read are logged; the tail target's ECX is not (it ignores it).
// LIMIT: the real API and the real callees never run (all mocked); only the call sequence, the registers and the EAX chain are checked.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00402950.cpp"

namespace {
void __fastcall M402E90(void* self, uint32_t edx) { lab::rec(0x00402E90, self, edx); }
uint32_t __stdcall MGetCurrentThread() {
    lab::rec(0x0063B188u, nullptr);
    return lab::ret32();
}
uint32_t pass(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H3340(uint32_t eaxIn, void* ecxIn, uint32_t edxIn, uint32_t a) {
    lab::rec(0x00403340, ecxIn, edxIn, a, eaxIn);
    return pass(eaxIn);
}
__declspec(naked) void M403340() { __asm { push dword ptr [esp + 4]
                                           push edx
                                           push ecx
                                           push eax
                                           call H3340
                                           add  esp, 16
                                           ret  4 } }
uint32_t __cdecl H3060(uint32_t eaxIn, void* ecxIn, uint32_t edxIn) {
    lab::rec(0x00403060, ecxIn, edxIn, eaxIn);
    return pass(eaxIn);
}
__declspec(naked) void M403060() { __asm { push edx
                                           push ecx
                                           push eax
                                           call H3060
                                           add  esp, 12
                                           ret } }
uint32_t __cdecl H2C70(uint32_t eaxIn) {
    lab::rec(0x00402C70, nullptr, eaxIn);
    return pass(eaxIn);
}
__declspec(naked) void M402C70() { __asm { push eax
                                           call H2C70
                                           add  esp, 4
                                           ret } }
struct IatPatch {
    uintptr_t slot; uint32_t old;
    IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x00402950, 69, FUN_00402950) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00402950;
    lab::CallMocks cm;
    cm.mock(0x00402A50, (void*)&lab::MockVoid<0x00402A50>::fn);
    cm.mock(0x00402E90, (void*)&M402E90);
    cm.mock(0x00402F30, (void*)&lab::MockVoid<0x00402F30>::fn);
    cm.mock(0x00403340, (void*)&M403340);
    cm.mock(0x00403060, (void*)&M403060);
    cm.mock(0x00402C70, (void*)&M402C70);
    cm.sites({0x00402953, 0x0040295F, 0x00402969, 0x0040297B, 0x0040298A, 0x00402990});
    if (!cm.ok()) c.fail("call mock setup failed");
    IatPatch patch(0x0063B188, (void*)&MGetCurrentThread);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00402950(self, nullptr); });
    }
}
