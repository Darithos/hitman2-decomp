// Differential test: ZEngineDataBase_SaveComVals (0x0041CBD0) against the original code. Global fixture 0x006A8C64 (g_pSysInterface, sysif.h; read TWICE: the first mocked call (0x00422270)
// swaps the system-interface global to a second block, which the original re-reads before 0x00422260). The two direct calls are mocked (they return pointers to two object blocks with
// vtables; ECX = the engine block is logged). Virtual slots: stream.vf2(3) (RET 4), o1.vf1(stream) (RET 4), o2.vf1(stream) (RET 4): the LAST one is a NAKED pass-through that returns its
// ENTRY EAX unchanged half of the time (EAX = the receiver in the original), so the reimplementation must preload EAX. The full 32-bit EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_SaveComVals.cpp"

namespace {
uint8_t* g_obj1 = nullptr;
uint8_t* g_obj2 = nullptr;
lab::SysIf* g_sysB = nullptr;
uint32_t g_flip = 0;
uint32_t __fastcall M422270(void* ecxv, void*) {
    lab::rec(0x422270u, ecxv);
    if (g_flip & 1) h2::gset<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_sysB->blk);   // the engine/system pointer changes under the function
    return (uint32_t)(uintptr_t)g_obj1;
}
uint32_t __fastcall M422260(void* ecxv, void*) {
    lab::rec(0x422260u, ecxv);
    return (uint32_t)(uintptr_t)g_obj2;
}
uint32_t __fastcall MSlot2(void* self, void*, uint32_t a1) { lab::rec(2u, self, a1); return lab::ret32(); }
uint32_t __fastcall MSlot1a(void* self, void*, void* stream) { lab::rec(0x101u, self, stream); return lab::ret32(); }
uint32_t __cdecl H(void* self, uint32_t eaxIn, void* stream) {
    lab::rec(0x102u, self, stream);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MSlot1b() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0041CBD0, 67, ZEngineDataBase_SaveComVals) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0041CBD0;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00422260, (void*)&M422260);
    cm.sites({0x0041CBEA, 0x0041CC02});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT svt, o1vt, o2vt;
    svt.set(2, (void*)&MSlot2);
    o1vt.set(1, (void*)&MSlot1a);
    o2vt.set(1, (void*)&MSlot1b);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t strm[0x40];
    alignas(16) uint8_t obj1[0x40];
    alignas(16) uint8_t obj2[0x40];
    g_obj1 = obj1;
    g_obj2 = obj2;
    lab::SysIf sys, sysB;
    g_sysB = &sysB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sc.add(obj1, sizeof obj1);
    sc.add(obj2, sizeof obj2);
    sys.declare(sc);
    sc.add(sysB.blk, sizeof sysB.blk);
    sc.add(sysB.engine, sizeof sysB.engine);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        lab::fill(c.rng, obj1, sizeof obj1);
        lab::fill(c.rng, obj2, sizeof obj2);
        sys.fill(c.rng);
        sysB.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                      // the first mock swaps the global: point it at the first block again
        lab::putp(strm, 0, svt.slot);
        lab::putp(obj1, 0, o1vt.slot);
        lab::putp(obj2, 0, o2vt.slot);
        g_flip = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::ZEngineDataBase_SaveComVals(self, nullptr, strm); });
    }
}
