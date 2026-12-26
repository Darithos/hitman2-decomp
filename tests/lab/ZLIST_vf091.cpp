// Differential test: ZLIST_vf091 (0x00445510) against the original code, entry EAX included (lab::EaxThunk: the original ends in `xor al,al` / `mov al,1` and never writes the other
// EAX bits itself). Globals: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = the engine object, only passed to the mocked GeomRefToPtr 0x00424330 (RET 4; null or a child object)).
// The list object at this+0x18 has a mock vtable: slot 18 = begin(&iter) (writes the whole 12-byte iterator, decides how many elements next() delivers), slot 20 = next(&iter):
// logs the iterator CONTENTS, returns a random reference. The child objects' slot 91 (0x16C, 2 args) is a NAKED mock that behaves like the leaky real target (ZLIST_vf091 itself,
// which can return its ENTRY EAX): it sometimes returns EAX untouched, so the reimplementation must preload ECX = EAX = the child object and EDX = its vtable pointer exactly like
// the original; it also returns AL zero / non-zero with random upper bits. Mocks randomly SWAP this+0x18 (two lists with different slot ids) and g_pSysInterface mid-walk.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZLIST_vf091.cpp"

namespace {
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* self = nullptr;
    uint8_t* lstA = nullptr;
    uint8_t* lstB = nullptr;
    uint8_t* blk2 = nullptr;
    int left = 0;
    void apply(uint32_t r) {
        if (r & 1) lab::putp(self, 0x18, (lab::get32(self, 0x18) == (uint32_t)(uintptr_t)lstA) ? (void*)lstB : (void*)lstA);
        if (r & 2) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)blk2);
    }
} g_ch;

template <unsigned ID> void __fastcall Begin(void* self, void*, uint32_t* it) {         // vf18 (RET 4)
    lab::rec(ID, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    g_ch.left = (int)(lab::ret32() % 4);
    g_ch.apply(lab::ret32() & lab::ret32());
}
template <unsigned ID> uint32_t __fastcall Next(void* self, void*, uint32_t* it) {      // vf20 (RET 4)
    lab::rec(ID, self, it[0], it[1], it[2]);
    if (g_ch.left > 0) { --g_ch.left; it[0] = lab::ret32() | 1u; } else it[0] = 0;
    it[1] = lab::ret32(); it[2] = lab::ret32();
    g_ch.apply(lab::ret32() & lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x424330, self, ref);
    g_ch.apply(lab::ret32() & lab::ret32());
    return (uint32_t)(uintptr_t)lab::retPtr();
}
uint32_t __cdecl H91(void* ecxv, uint32_t eaxIn, void* edxv, uint32_t a, uint32_t b) {
    lab::rec(91, ecxv, a, b);
    lab::rec(0x1091, edxv, (void*)(uintptr_t)lab::get32(ecxv, 0));
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: case 1: return eaxIn;                                                  // writes nothing (AL = low byte of the object pointer)
        case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                 // AL only
        case 3: return lab::ret32() & 0xFFFFFF00u;                                     // AL = 0, random upper bits
        case 4: return (lab::ret32() & 0xFFFFFF00u) | ((lab::ret32() | 1u) & 0xFFu);   // AL maybe non-zero, random upper bits
        default: return lab::ret32();
    }
}
__declspec(naked) void M91() {                                                       // __thiscall(ecx; a, b), RET 8: H91(ecx, eax, edx, a, b)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push edx
        push eax
        push ecx
        call H91
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x00445510, 134, ZLIST_vf091) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x00445510);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x00445552});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, vtObj;
    vtA.set(18, (void*)&Begin<18>);  vtA.set(20, (void*)&Next<20>);
    vtB.set(18, (void*)&Begin<0x118>); vtB.set(20, (void*)&Next<0x120>);
    vtObj.set(91, (void*)&M91);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t lstA[0x40];
    alignas(16) uint8_t lstB[0x40];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    alignas(16) uint8_t blk2[0x200];
    alignas(16) uint8_t engine2[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(lstA, sizeof lstA);
    sc.add(lstB, sizeof lstB);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(blk2, sizeof blk2);
    sc.add(engine2, sizeof engine2);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.self = self; g_ch.lstA = lstA; g_ch.lstB = lstB; g_ch.blk2 = blk2;
    lab::g_retPtrs = {nullptr, objA, objB, objA};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, lstA, sizeof lstA);
        lab::fill(c.rng, lstB, sizeof lstB);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, blk2, sizeof blk2);
        lab::fill(c.rng, engine2, sizeof engine2);
        sys.fill(c.rng);
        lab::putp(lstA, 0, vtA.slot);
        lab::putp(lstB, 0, vtB.slot);
        lab::putp(objA, 0, vtObj.slot);
        lab::putp(objB, 0, vtObj.slot);
        lab::putp(blk2, 0x98, engine2);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);                 // a mock may have switched the global in the previous case
        const uint32_t k = c.rng.below(8);
        lab::putp(self, 0x18, k == 0 ? nullptr : (k & 1) ? (void*)lstA : (void*)lstB);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        const uint32_t ke = c.rng.u32();
        th.set(ke);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZLIST_vf091(self, ke, a1, a2); });
    }
}
