// Differential test: ZPlayer_vf325 (0x0045F510) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = the engine object, passed as `this` to the mocked
// direct call 0x00424310). Mocked: `this` slots 312 (the hand list result: 0, 1, 2 or random), 271 (RET 8), 316 (RET 4) in two vtable variants for `this` (chosen and flipped at random by
// the mocks, so a stale vtable pointer shows up in the log), and the object's slot 171 (RET 8): a NAKED mock that sometimes returns its ENTRY EAX unchanged (like ZGROUP_vf131
// `xor al,al; ret 4` does): the original then returns the object's vtable pointer in EAX, the reimplementation must preload the same EAX. g_pSysInterface is also switched by a mock.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZPlayer_vf325.cpp"

namespace {
constexpr unsigned kSlotA = 312, kSlotC = 316, kCode1 = 6, kCode2 = 10;

struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* self = nullptr;
    uint8_t* blk2 = nullptr;
    lab::MockVT* vtSA = nullptr;
    lab::MockVT* vtSB = nullptr;
    void flipVt() { lab::putp(self, 0, (lab::get32(self, 0) == (uint32_t)(uintptr_t)vtSA->slot) ? (void*)vtSB->slot : (void*)vtSA->slot); }
    void apply(uint32_t r, bool allowSys) {
        if (r & 4) flipVt();
        if ((r & 8) && allowSys) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)blk2);
    }
} g_ch;

template <unsigned V> struct SelfM {
    static uint32_t __fastcall mA(void* s, void*) {                            // the hand-list result, compared as a full EAX against 0 and 1
        lab::rec(kSlotA + V * 0x1000, s);
        g_ch.apply(lab::ret32() & lab::ret32(), true);
        const uint32_t r = lab::ret32();
        switch (r & 7) { case 0: case 1: return 0u; case 2: case 3: case 4: return 1u; case 5: return 2u; default: return lab::ret32(); }
    }
    static uint32_t __fastcall m271(void* s, void*, uint32_t a, uint32_t b) { lab::rec(271 + V * 0x1000, s, a, b); g_ch.apply(lab::ret32() & lab::ret32(), false); return lab::ret32(); }   // RET 8
    static uint32_t __fastcall mC(void* s, void*, uint32_t a) { lab::rec(kSlotC + V * 0x1000, s, a); g_ch.apply(lab::ret32() & lab::ret32(), false); return lab::ret32(); }         // RET 4
};

uint32_t __cdecl H171(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a, uint32_t b) {
    lab::rec(id, ecxv, a, b);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                            // returns without writing EAX (the vtable pointer of the object)
    if ((r & 3) == 1) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);   // a `mov al,..; ret` method
    return lab::ret32();
}
__declspec(naked) void M171() {                                                // __thiscall, 2 stack args, RET 8: H171(ecx, eax, 171, a1, a2)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push 171
        push eax
        push ecx
        call H171
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x0045F510, 134, ZPlayer_vf325) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);                     // EAX = the result of the last call
    const Fn original = (Fn)0x0045F510;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);          // __thiscall, 1 stack arg
    cm.sites({0x0045F573});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSA, vtSB, vtObj;
    vtSA.set(kSlotA, (void*)&SelfM<0>::mA); vtSA.set(271, (void*)&SelfM<0>::m271); vtSA.set(kSlotC, (void*)&SelfM<0>::mC);
    vtSB.set(kSlotA, (void*)&SelfM<1>::mA); vtSB.set(271, (void*)&SelfM<1>::m271); vtSB.set(kSlotC, (void*)&SelfM<1>::mC);
    vtObj.set(171, (void*)&M171);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    alignas(16) uint8_t blk2[0x200];
    alignas(16) uint8_t engine2[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(blk2, sizeof blk2);
    sc.add(engine2, sizeof engine2);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.self = self; g_ch.blk2 = blk2; g_ch.vtSA = &vtSA; g_ch.vtSB = &vtSB;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, blk2, sizeof blk2);
        lab::fill(c.rng, engine2, sizeof engine2);
        sys.fill(c.rng);
        lab::putp(blk2, 0x98, engine2);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);                // a mock may have switched the global to blk2 in the previous case
        lab::putp(self, 0, (c.rng.u32() & 1) ? (void*)vtSA.slot : (void*)vtSB.slot);
        lab::putp(obj, 0, vtObj.slot);
        void* const o = (c.rng.u32() & 3) == 0 ? nullptr : (void*)obj;
        const uint32_t flag = (c.rng.u32() & 1) ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32();   // low byte 0 half of the time (the upper bytes are junk: only the byte counts)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, o, flag); }, [&] { return h2::impl::ZPlayer_vf325(self, nullptr, o, flag); });
    }
}
