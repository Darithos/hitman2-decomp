// Differential test: ZPlayer_vf364 (0x0045EDA0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = the engine object whose +0x1C4B is the scene COM:
// the real 0x00422270 (`lea`) runs, the COM has a mock vtable with slot 34). Mocked: the direct calls RegisterZMsg 0x004206E0 (RET 0x10) and 0x0045ED70, `this` slots 314/311/310/315/71
// (two vtable variants for `this`, chosen/flipped at random, so a stale vtable pointer shows up in the log), the two hand items A/B (slots 203, 196 and 211) and their slot-203 objects.
// Callee-EAX: slots 203 and 196 are NAKED mocks that sometimes return their ENTRY EAX unchanged (like a real `mov al,..; ret` method): the original then has EAX = EBX (first vf203 call),
// the vtable pointer of B (second vf203 call: the fake vtable below makes that survivable) or the object itself (vf196) in the result, and the reimplementation must preload the same EAX.
// Mocks also CHANGE state the function reads again (this's vtable, g_pSysInterface), to expose a re-read the original does not do (or the other way round).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZPlayer_vf364.cpp"

namespace {
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* self = nullptr;
    uint8_t* blk2 = nullptr;
    lab::MockVT* vtSA = nullptr;
    lab::MockVT* vtSB = nullptr;
    uint8_t *A = nullptr, *B = nullptr, *ca = nullptr, *cb = nullptr;
    void flipVt() { lab::putp(self, 0, (lab::get32(self, 0) == (uint32_t)(uintptr_t)vtSA->slot) ? (void*)vtSB->slot : (void*)vtSA->slot); }
    void apply(uint32_t r, bool allowSys) {
        if (r & 4) flipVt();
        if ((r & 8) && allowSys) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)blk2);
    }
    uint32_t pickItem() {                                                      // an object that has a vtable with slot 196 (the hand items and their sub objects)
        switch (lab::ret32() & 3) { case 0: return (uint32_t)(uintptr_t)ca; case 1: return (uint32_t)(uintptr_t)cb; case 2: return (uint32_t)(uintptr_t)A; default: return (uint32_t)(uintptr_t)B; }
    }
} g_ch;

// ---- `this` slots (V = vtable variant, so the log shows which vtable was used)
template <unsigned V> struct SelfM {
    static uint32_t __fastcall m314(void* s, void*, uint32_t a) { lab::rec(314 + V * 0x1000, s, a); g_ch.apply(lab::ret32() & lab::ret32(), false); return lab::ret32(); }
    static uint32_t __fastcall m315(void* s, void*, uint32_t a) { lab::rec(315 + V * 0x1000, s, a); g_ch.apply(lab::ret32() & lab::ret32(), false); return lab::ret32(); }
    static uint32_t __fastcall m311(void* s, void*) {                          // hand item A, B or none (full EAX)
        lab::rec(311 + V * 0x1000, s);
        g_ch.apply(lab::ret32() & lab::ret32(), false);
        const uint32_t r = lab::ret32();
        return (r & 7) == 0 ? 0u : (r & 7) == 1 ? (uint32_t)(uintptr_t)g_ch.B : (uint32_t)(uintptr_t)g_ch.A;
    }
    static uint32_t __fastcall m310(void* s, void*) {
        lab::rec(310 + V * 0x1000, s);
        g_ch.apply(lab::ret32() & lab::ret32(), false);
        const uint32_t r = lab::ret32();
        return (r & 7) == 0 ? 0u : (r & 7) == 1 ? (uint32_t)(uintptr_t)g_ch.A : (uint32_t)(uintptr_t)g_ch.B;
    }
    static uint32_t __fastcall m71(void* s, void*, uint32_t a, uint32_t b, uint32_t c) { lab::rec(71 + V * 0x1000, s, a, b, c); return lab::ret32(); }   // RET 0xC
};

// ---- the hand items / their objects: naked mocks that may return the entry EAX unchanged
uint32_t __cdecl H203(void* ecxv, uint32_t eaxIn, uint32_t id) {
    lab::rec(id, ecxv);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                            // returns without writing EAX
    return g_ch.pickItem();
}
uint32_t __cdecl H196(void* ecxv, uint32_t eaxIn, uint32_t id) {
    lab::rec(id, ecxv);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) return eaxIn;                                            // returns without writing EAX: an object pointer, not 0/1
    switch ((r >> 3) & 7) { case 0: case 1: case 2: return 0u; case 3: case 4: case 5: return 1u; case 6: return 2u; default: return lab::ret32(); }
}
__declspec(naked) void M203() {                                                // __thiscall, no stack args, RET 0
    __asm {
        push 203
        push eax
        push ecx
        call H203
        add  esp, 12
        ret
    }
}
__declspec(naked) void M196() {
    __asm {
        push 196
        push eax
        push ecx
        call H196
        add  esp, 12
        ret
    }
}
uint32_t __fastcall M211(void* s, void*, uint32_t a) { lab::rec(211, s, a); return lab::ret32(); }      // RET 4

uint32_t __fastcall M88(void* self, void*, uint32_t a1, uint32_t* out) {          // COM slot 34 (RET 8): (name, &out)
    lab::rec(34, self, a1, *out);                                                  // *out must still be 0 here
    const uint32_t r = lab::ret32();
    *out = (r & 1) ? 0u : (lab::ret32() | 1u);
    g_ch.apply(lab::ret32() & lab::ret32(), true);
    return lab::ret32();
}
uint32_t __fastcall M4206E0(void* self, void*, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x4206E0, self, a, b, c, d);
    g_ch.apply(lab::ret32() & lab::ret32(), false);
    return lab::ret32();
}
uint32_t __fastcall M45ED70(void* self, void*) { lab::rec(0x45ED70, self); return lab::ret32(); }
} // namespace

LAB_TEST(0x0045EDA0, 285, ZPlayer_vf364) {
    typedef uint32_t(__thiscall * Fn)(void*);                                      // EAX = the result of 0x45ED70
    const Fn original = (Fn)0x0045EDA0;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.mock(0x0045ED70, (void*)&M45ED70);
    cm.sites({0x0045EEA1, 0x0045EEB2});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSA, vtSB, vtItem, vtFake, comVT;
    vtSA.set(314, (void*)&SelfM<0>::m314); vtSA.set(315, (void*)&SelfM<0>::m315); vtSA.set(311, (void*)&SelfM<0>::m311); vtSA.set(310, (void*)&SelfM<0>::m310); vtSA.set(71, (void*)&SelfM<0>::m71);
    vtSB.set(314, (void*)&SelfM<1>::m314); vtSB.set(315, (void*)&SelfM<1>::m315); vtSB.set(311, (void*)&SelfM<1>::m311); vtSB.set(310, (void*)&SelfM<1>::m310); vtSB.set(71, (void*)&SelfM<1>::m71);
    vtItem.set(203, (void*)&M203); vtItem.set(196, (void*)&M196); vtItem.set(211, (void*)&M211);
    vtFake.set(203, (void*)&M203); vtFake.set(196, (void*)&M196); vtFake.set(211, (void*)&M211);
    vtItem.set(0, vtFake.slot);                                                     // a leaked "object" = an item's vtable pointer: its dword 0 is this fake vtable (the leak path survives)
    comVT.set(34, (void*)&M88);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t A[0x40], B[0x40], ca[0x40], cb[0x40];
    alignas(16) uint8_t blk2[0x200];
    alignas(16) uint8_t engine2[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(A, sizeof A); sc.add(B, sizeof B); sc.add(ca, sizeof ca); sc.add(cb, sizeof cb);
    sc.add(blk2, sizeof blk2);
    sc.add(engine2, sizeof engine2);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.self = self; g_ch.blk2 = blk2; g_ch.vtSA = &vtSA; g_ch.vtSB = &vtSB;
    g_ch.A = A; g_ch.B = B; g_ch.ca = ca; g_ch.cb = cb;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, A, sizeof A); lab::fill(c.rng, B, sizeof B); lab::fill(c.rng, ca, sizeof ca); lab::fill(c.rng, cb, sizeof cb);
        lab::fill(c.rng, blk2, sizeof blk2);
        lab::fill(c.rng, engine2, sizeof engine2);
        sys.fill(c.rng);
        lab::putp(blk2, 0x98, engine2);
        lab::putp(engine2, 0, vtFake.slot);
        lab::putp(sys.engine, 0x1C4B, comVT.slot);                                  // the scene COM object (engine + 0x1C4B): its dword 0 is the mock vtable
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);                // a mock may have switched the global to blk2 in the previous case
        lab::putp(self, 0, (c.rng.u32() & 1) ? (void*)vtSA.slot : (void*)vtSB.slot);
        lab::putp(A, 0, vtItem.slot); lab::putp(B, 0, vtItem.slot); lab::putp(ca, 0, vtItem.slot); lab::putp(cb, 0, vtItem.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPlayer_vf364(self, nullptr); });
    }
}
