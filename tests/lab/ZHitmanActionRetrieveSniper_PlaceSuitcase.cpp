// Differential test: ZHitmanActionRetrieveSniper_PlaceSuitcase (0x005271B0) against the original code. Two virtual calls on the objects at this+0x10 (slot 34) and this+0x0C (slot 31),
// both taking the pointer to a 12-byte local buffer (0, 0, -75.0f). The mocks log the 12 buffer BYTES (the stack address differs between the runs) and the slot-34 mock rewrites the
// buffer, so the second call proves the same buffer is passed on; it also sometimes swaps the vtable of the second object (the original re-reads the vtable after the first call).
// The slot-31 mock is a NAKED EAX pass-through (sometimes returns without writing EAX, sometimes only AL) so the original's EAX = the vtable pointer at the call is checked in full.
// The two objects alias in some cases.
#include "lab.h"
#include "../../src/engine/ZHitmanActionRetrieveSniper_PlaceSuitcase.cpp"

namespace {
uint8_t* g_obj2 = nullptr;
lab::MockVT* g_vtB = nullptr;

uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
void LogBuf(const uint32_t* p) { for (int i = 0; i < 3; ++i) lab::g_env.log.push_back(p[i]); }

uint32_t __fastcall M34(void* self, void*, uint32_t* p) {
    lab::rec(34, self);
    LogBuf(p);
    if (lab::ret32() & 1) { p[0] = lab::ret32(); p[1] = lab::ret32(); p[2] = lab::ret32(); }
    if (lab::ret32() % 3 == 0 && g_obj2 && g_obj2 != (uint8_t*)self) lab::putp(g_obj2, 0, g_vtB->slot);
    return lab::ret32();
}
uint32_t __cdecl H31(uint32_t id, uint32_t eaxIn, void* self, uint32_t* p) {
    lab::rec(id, self, eaxIn);
    LogBuf(p);
    return PartialEax(eaxIn);
}
__declspec(naked) void M31() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       push 31
                                       call H31
                                       add  esp, 16
                                       ret  4 } }
__declspec(naked) void M31B() { __asm { push dword ptr [esp + 4]
                                        push ecx
                                        push eax
                                        push 1031
                                        call H31
                                        add  esp, 16
                                        ret  4 } }
} // namespace

LAB_TEST(0x005271B0, 64, ZHitmanActionRetrieveSniper_PlaceSuitcase) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005271B0;
    lab::MockVT vt, vtB;
    vt.set(34, (void*)&M34);
    vt.set(31, (void*)&M31);
    vtB.set(34, (void*)&M34);
    vtB.set(31, (void*)&M31B);
    g_vtB = &vtB;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t o1[0x20];
    alignas(16) uint8_t o2[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        uint8_t* b = (c.rng.below(4) == 0) ? o1 : o2;                        // aliasing case: the same object for both calls
        lab::putp(o1, 0, vt.slot);
        lab::putp(o2, 0, vt.slot);
        lab::putp(self, 0x10, o1);
        lab::putp(self, 0x0C, b);
        g_obj2 = b;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHitmanActionRetrieveSniper_PlaceSuitcase(self, nullptr); });
    }
    g_obj2 = nullptr;
}
