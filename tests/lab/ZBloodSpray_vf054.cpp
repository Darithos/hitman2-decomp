// Differential test: ZBloodSpray_vf054 (0x0042D070) against the original code. Lab v2:
//   0x0042D020  direct call, __thiscall RET 8, args (a1, a2), mocked via callmock.h: returns 0xFFFFFFFF about a third of the time (the "not found" exit with EAX = -1) else a random index;
//               it also swaps the object's vtable pointer between two mock vtables, so the test shows that `mov edx,[esi]` is read AFTER the call.
//   slot 128    (`call [vtable+0x200]`, RET 0x18 = six stack dwords: idx, a1, a3, a4, a5, a6) mocked through both MockVTs by one NAKED pass-through mock that, like the real
//               ZBloodSpray_vf128 (0x0042DF80, which returns at once, without touching EAX, when its 4th argument is zero), sometimes returns WITHOUT writing EAX (= the EAX it was
//               entered with, which must be the 0x0042D020 result), sometimes writes only AL, otherwise a full random EAX. The full EAX is compared; it is only right when the
//               reimplementation preloads EAX = idx for the virtual call (naked thunk). The mock logs the arguments and which vtable it was reached through.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBloodSpray_vf054.cpp"

namespace {
lab::MockVT* g_vtB = nullptr;
lab::MockVT* g_vtA = nullptr;
uint8_t* g_self = nullptr;

uint32_t __fastcall M42D020(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x0042D020, self, a, b);
    if (g_self) {
        const uint32_t k = lab::ret32() % 3;
        if (k == 0) lab::putp(g_self, 0, g_vtB->slot);
        else if (k == 1) lab::putp(g_self, 0, g_vtA->slot);
    }
    if (lab::ret32() % 3 == 0) return 0xFFFFFFFFu;
    return lab::ret32() & 0x7FFFFFFFu;
}
uint32_t __cdecl H128(void* ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    lab::rec(128, ecxv, a1, a2, a3, a4, a5, a6);
    lab::g_env.log.push_back(lab::get32(ecxv, 0));                                       // which vtable we were reached through
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;                                                           // returned without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                  // only AL written
        default: return lab::ret32();
    }
}
__declspec(naked) void M128() {             // __thiscall, six stack arguments, RET 0x18: calls H128(ecx, eax, a1..a6) and returns its result
    __asm {
        push dword ptr [esp + 0x18]         // a6   (each push moves the next-lower argument to the same displacement)
        push dword ptr [esp + 0x18]         // a5
        push dword ptr [esp + 0x18]         // a4
        push dword ptr [esp + 0x18]         // a3
        push dword ptr [esp + 0x18]         // a2
        push dword ptr [esp + 0x18]         // a1
        push eax
        push ecx
        call H128
        add  esp, 32
        ret  0x18
    }
}
} // namespace

LAB_TEST(0x0042D070, 61, ZBloodSpray_vf054) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);   // RET 28
    const Fn original = (Fn)0x0042D070;
    lab::MockVT vtA, vtB;
    vtA.set(128, (void*)&M128);
    vtB.set(128, (void*)&M128);
    g_vtA = &vtA;
    g_vtB = &vtB;
    lab::CallMocks cm;
    cm.mock(0x0042D020, (void*)&M42D020);
    cm.sites({0x0042D07E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, (i & 1) ? vtA.slot : vtB.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32(), a7 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5, a6, a7); },
                  [&] { return h2::impl::ZBloodSpray_vf054(self, nullptr, a1, a2, a3, a4, a5, a6, a7); });
    }
    g_self = nullptr;
}
