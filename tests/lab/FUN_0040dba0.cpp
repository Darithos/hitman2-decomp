// Differential test: FUN_0040dba0 (0x0040DBA0) against the original code. thiscall (this ignored) + one stack argument (RET 4): `obj->vf14(); return obj->vf12(1);`.
// obj has a mock vtable: slot 14 (+0x38) is a NAKED pass-through with RET 0, slot 12 (+0x30) one with RET 4 (the pushed 1). Both return their entry EAX unchanged / only AL / a full EAX:
// the entry EAX of the first call is the vtable pointer, that of the second is the first call's result (callee-EAX rule). The first mock sometimes replaces the object's vtable pointer
// (the original re-reads [obj] after the call; slot 12 of the second vtable logs under another number), so a version that cached the vtable shows in the log.
#include "lab.h"
#include "../../src/engine/FUN_0040dba0.cpp"

namespace {
uint8_t* g_obj = nullptr;
void** g_vt2 = nullptr;
uint32_t Pick(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H14(void* self, uint32_t eaxIn) {
    lab::rec(14, self);
    if (lab::ret32() & 1) lab::putp(g_obj, 0, g_vt2);                  // swap the vtable pointer
    return Pick(eaxIn);
}
uint32_t __cdecl H12(void* self, uint32_t eaxIn, uint32_t a1) { lab::rec(12, self, a1); return Pick(eaxIn); }
uint32_t __cdecl H12b(void* self, uint32_t eaxIn, uint32_t a1) { lab::rec(112, self, a1); return Pick(eaxIn); }
__declspec(naked) void M14() { __asm { push eax
                                        push ecx
                                        call H14
                                        add  esp, 8
                                        ret } }                          // thiscall, no stack argument (RET)
__declspec(naked) void M12() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        call H12
                                        add  esp, 12
                                        ret  4 } }
__declspec(naked) void M12b() { __asm { push dword ptr [esp + 4]
                                         push eax
                                         push ecx
                                         call H12b
                                         add  esp, 12
                                         ret  4 } }
} // namespace

LAB_TEST(0x0040DBA0, 25, FUN_0040dba0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0040DBA0;
    lab::MockVT vt, vt2;
    vt.set(14, (void*)&M14);
    vt.set(12, (void*)&M12);
    vt2.set(14, (void*)&M14);
    vt2.set(12, (void*)&M12b);
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t obj[0x20];
    g_obj = obj;
    g_vt2 = vt2.slot;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::FUN_0040dba0(self, nullptr, obj); });
    }
}
