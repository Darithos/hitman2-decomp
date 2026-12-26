// Differential test: CClothBundle_Init (0x004CB9E0, __thiscall(geom, rd), RET 8). Global fixture lab::SysIf (g_pSysInterface; the action table at [engine+0xAE0] is a mock object).
// Virtual mocks: slot 0 of the action table (two arguments) and slot 9 of the bundle's geometry [this+0x6E] are NAKED: they log ECX, their arguments and their entry EAX (the vtable pointer in the
// original) and return the entry EAX / random / (slot 9) the engine's [+0xAD8] value (the equal branch); slots 48 (one argument) / 11 of the geometry; slot 34 of the scene object (logs the name,
// writes a random ref through the out pointer; the pointer itself is not logged: the original passes its own argument slot); slot 115 of the final object is a NAKED pass-through (entry EAX = p)
// with one argument. Direct mocks: 0x004CBAF0 (RET 4), 0x004CBC00, 0x00422270 (returns the scene object), 0x0040D7D0 (zero half of the time), 0x00424310 (RET 4), 0x004CC110 (RET 8),
// 0x005BBD20 (RET 4), 0x00424330 (RET 4: the object or 0). [this+0x80] is zero / non-zero.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CClothBundle_Init.cpp"

namespace {
alignas(16) uint8_t cbi_scene[0x20], cbi_p[0x20];
uint8_t* cbi_eng = nullptr;
uint32_t cbi_res(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl cbi_H0(uint32_t eaxIn, uint32_t ecxIn, uint32_t a, uint32_t b) { lab::rec(0, (void*)(uintptr_t)ecxIn, a, b, eaxIn); return cbi_res(eaxIn); }
__declspec(naked) void cbi_M0() { __asm { push dword ptr [esp + 8]
                                          push dword ptr [esp + 8]
                                          push ecx
                                          push eax
                                          call cbi_H0
                                          add  esp, 16
                                          ret  8 } }
uint32_t __cdecl cbi_H9(uint32_t eaxIn, uint32_t ecxIn) {
    lab::rec(9, (void*)(uintptr_t)ecxIn, eaxIn);
    if (lab::ret32() % 3 == 0) return lab::get32(cbi_eng, 0xAD8);
    return cbi_res(eaxIn);
}
__declspec(naked) void cbi_M9() { __asm { push ecx
                                          push eax
                                          call cbi_H9
                                          add  esp, 8
                                          ret } }
uint32_t __cdecl cbi_H115(uint32_t eaxIn, uint32_t ecxIn, uint32_t a) { lab::rec(115, (void*)(uintptr_t)ecxIn, a, eaxIn); return cbi_res(eaxIn); }
__declspec(naked) void cbi_M115() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call cbi_H115
                                            add  esp, 12
                                            ret  4 } }
uint32_t __fastcall cbi_M34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name);
    *out = lab::ret32();
    return lab::ret32();
}
void* __fastcall cbi_Scene(void* self, void*) { lab::rec(0x00422270, self); return cbi_scene; }
void* __fastcall cbi_Ptr(void* self, void*, uint32_t ref) { lab::rec(0x00424330, self, ref); return (lab::ret32() % 4 == 0) ? nullptr : (void*)cbi_p; }
}

LAB_TEST(0x004CB9E0, 262, CClothBundle_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x004CB9E0;
    lab::CallMocks cm;
    cm.mock(0x004CBAF0, (void*)&lab::MockU32<0x004CBAF0, uint32_t>::fn);
    cm.mock(0x00422270, (void*)&cbi_Scene);
    cm.mock(0x0040D7D0, (void*)&lab::MockZ<0x0040D7D0>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x004CC110, (void*)&lab::MockU32<0x004CC110, uint32_t, uint32_t>::fn);
    cm.mock(0x005BBD20, (void*)&lab::MockU32<0x005BBD20, uint32_t>::fn);
    cm.mock(0x004CBC00, (void*)&lab::MockU32<0x004CBC00>::fn);
    cm.mock(0x00424330, (void*)&cbi_Ptr);
    cm.sites({0x004CB9E9, 0x004CBA3D, 0x004CBA62, 0x004CBA81, 0x004CBA89, 0x004CBAA3, 0x004CBAB4, 0x004CBAC9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtT, vtG, vtS, vtP;
    vtT.set(0, (void*)&cbi_M0);
    vtG.set(9, (void*)&cbi_M9);
    vtG.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    vtG.set(11, (void*)&lab::MockU32<11>::fn);
    vtS.set(34, (void*)&cbi_M34);
    vtP.set(115, (void*)&cbi_M115);
    alignas(16) uint8_t self[0x100], tbl[0x20], geom[0x20];
    lab::SysIf sys;
    cbi_eng = sys.engine;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tbl, sizeof tbl);
    sc.add(geom, sizeof geom);
    sc.add(cbi_scene, sizeof cbi_scene);
    sc.add(cbi_p, sizeof cbi_p);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tbl, sizeof tbl);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, cbi_scene, sizeof cbi_scene);
        lab::fill(c.rng, cbi_p, sizeof cbi_p);
        sys.fill(c.rng);
        lab::putp(sys.engine, 0xAE0, tbl);
        lab::putp(tbl, 0, vtT.slot);
        lab::putp(geom, 0, vtG.slot);
        lab::putp(cbi_scene, 0, vtS.slot);
        lab::putp(cbi_p, 0, vtP.slot);
        lab::putp(self, 0x6E, geom);
        if (c.rng.below(3) == 0) self[0x80] = 0;
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (void*)(uintptr_t)a1, (void*)(uintptr_t)a2); },
                  [&] { return h2::impl::CClothBundle_Init(self, nullptr, (void*)(uintptr_t)a1, (void*)(uintptr_t)a2); });
    }
}
