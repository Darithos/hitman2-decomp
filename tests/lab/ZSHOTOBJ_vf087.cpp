// Differential test: ZSHOTOBJ_vf087 (0x00487AF0) against the original code (x87: run it at FNLAB_PC=24, 53 and 64). Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = the engine
// object, passed as `this` to the mocked direct call 0x00424310 at two sites; a mock switches the global to a second block so that a missing re-read shows). Mocked: `this` slots
// 128/132/131/85 in two vtable variants (flipped by mocks: the original keeps the vtable it read for vf132 and vf131 in EBP, and reads it fresh for vf128/vf85), the object's slots 203/180
// (naked mocks that sometimes return their ENTRY EAX unchanged), 194 (writes the 12-byte local, returns AL), 199 (float), and the objects behind slot 203: slots 201/203 (floats, returned as
// DOUBLES with more precision than a float: a premature rounding to float shows at precision control 53/64) and 195 (naked, may return the entry EAX = the vf194 result). When slot 203
// "leaks" EBX = the object's vtable pointer, whose dword 0 is a fake vtable that carries the same mocks, so the leaky path is survivable. Pointers to the stack local are not logged (the two
// runs have different stack addresses); the bytes the callees see behind them are.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSHOTOBJ_vf087.cpp"

namespace {
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* self = nullptr;
    uint8_t* blk2 = nullptr;
    uint8_t* obj2 = nullptr;
    lab::MockVT* vtSA = nullptr;
    lab::MockVT* vtSB = nullptr;
    void flipVt() { lab::putp(self, 0, (lab::get32(self, 0) == (uint32_t)(uintptr_t)vtSA->slot) ? (void*)vtSB->slot : (void*)vtSA->slot); }
    void apply(uint32_t r, bool allowSys) {
        if (r & 4) flipVt();
        if ((r & 8) && allowSys) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)blk2);
    }
} g_ch;

double randD() {                                                               // a value that FLDs into ST0 with more than float precision
    const uint32_t k = lab::ret32();
    switch (k & 7) {
        case 0: { const uint32_t v = lab::specialF32q(lab::g_env.ret); float f; memcpy(&f, &v, 4); return (double)f; }
        case 1: return 0.0;
        case 2: return ((double)lab::ret32() / 4294967296.0 - 0.5) * 2000.0;                                            // 32 significant bits
        case 3: { const uint64_t m = ((uint64_t)lab::ret32() << 32) | lab::ret32(); double d; const uint64_t b = 0x3FF0000000000000ull | (m & 0x000FFFFFFFFFFFFFull); memcpy(&d, &b, 8); return d * ((k & 8) ? 100.0 : -37.0); }   // 53 significant bits
        case 4: return (k & 8) ? 1e30 : -1e30;
        case 5: return (k & 8) ? 1e-40 : 3.4e38;
        case 6: return (double)lab::retF();
        default: return ((double)lab::ret32() / 4294967296.0) * 3.0;
    }
}

// ---- `this` slots (V = vtable variant)
template <unsigned V> struct SelfM {
    static uint32_t __fastcall m128(void* s, void*) { lab::rec(128 + V * 0x1000, s); g_ch.apply(lab::ret32() & lab::ret32(), false); return lab::ret32(); }
    static uint32_t __fastcall m85(void* s, void*) { lab::rec(85 + V * 0x1000, s); g_ch.apply(lab::ret32() & lab::ret32(), false); return lab::ret32(); }
    static uint32_t __fastcall m132(void* s, void*, uint32_t a, uint32_t b) { lab::rec(132 + V * 0x1000, s, a, b); g_ch.apply(lab::ret32() & lab::ret32(), false); return lab::ret32(); }     // RET 8
    static uint32_t __fastcall m131(void* s, void*, uint8_t* p, uint32_t f, uint32_t e) {                                    // RET 12 like the real 0x00487CB0: (buf, float bits, the vf195 result)
        lab::rec(131 + V * 0x1000, s, f, e, lab::get32(p, 0), lab::get32(p, 4), lab::get32(p, 8));                           // the 12 bytes behind the pointer
        return lab::ret32();
    }
};

// ---- the object (EDI) and the object behind its slot 203 (EBX): naked mocks that may return the entry EAX unchanged
uint32_t __cdecl H203(void* ecxv, uint32_t eaxIn, uint32_t id) {
    lab::rec(id, ecxv);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                            // returns without writing EAX: obj's vtable pointer
    return (uint32_t)(uintptr_t)g_ch.obj2;
}
uint32_t __cdecl H180(void* ecxv, uint32_t eaxIn, uint32_t id) {
    lab::rec(id, ecxv);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                            // EAX at the call = EBX
    return lab::ret32();
}
uint32_t __cdecl H195(void* ecxv, uint32_t eaxIn, uint32_t id) {
    lab::rec(id, ecxv);
    g_ch.apply(lab::ret32() & lab::ret32(), false);                            // may flip this's vtable between the vtable read and the vf131 call
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                            // EAX at the call = the vf194 result
    return lab::ret32();
}
__declspec(naked) void M203() {                                                // __thiscall, no stack args, RET 0: H203(ecx, eax, 203)
    __asm {
        push 203
        push eax
        push ecx
        call H203
        add  esp, 12
        ret
    }
}
__declspec(naked) void M180() {                                                // __thiscall, no stack args, RET 0: H180(ecx, eax, 180)
    __asm {
        push 180
        push eax
        push ecx
        call H180
        add  esp, 12
        ret
    }
}
__declspec(naked) void M195() {                                                // __thiscall, no stack args, RET 0: H195(ecx, eax, 195)
    __asm {
        push 195
        push eax
        push ecx
        call H195
        add  esp, 12
        ret
    }
}

uint32_t __fastcall M194(void* s, void*, uint8_t* p) {                         // RET 4: writes the whole 12-byte local, returns AL (non-zero 2/3 of the time) with junk above
    lab::rec(194, s);
    for (int i = 0; i < 3; ++i) lab::put32(p, 4 * i, lab::ret32());
    g_ch.apply(lab::ret32() & lab::ret32(), false);
    const uint32_t r = lab::ret32();
    return (lab::ret32() & 0xFFFFFF00u) | ((r % 3 == 0) ? 0u : ((r >> 8) | 1u) & 0xFFu);
}
double __fastcall M199(void* s, void*) { lab::rec(199, s); g_ch.apply(lab::ret32() & lab::ret32(), false); return randD(); }   // NO arguments (arity from the real slot-131 RET 0xC, not from the caller's pushes), float in ST0
double __fastcall M201(void* s, void*) { lab::rec(201, s); return randD(); }
double __fastcall M203f(void* s, void*) { lab::rec(0x1203, s); return randD(); }

uint32_t __fastcall M424310(void* s, void*, uint32_t a) {
    lab::rec(0x424310, s, a);
    g_ch.apply(lab::ret32() & lab::ret32(), true);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00487AF0, 218, ZSHOTOBJ_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x00487AF0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&M424310);
    cm.sites({0x00487B38, 0x00487B4B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSA, vtSB, vtO, vtB, vtFake;
    vtSA.set(128, (void*)&SelfM<0>::m128); vtSA.set(132, (void*)&SelfM<0>::m132); vtSA.set(131, (void*)&SelfM<0>::m131); vtSA.set(85, (void*)&SelfM<0>::m85);
    vtSB.set(128, (void*)&SelfM<1>::m128); vtSB.set(132, (void*)&SelfM<1>::m132); vtSB.set(131, (void*)&SelfM<1>::m131); vtSB.set(85, (void*)&SelfM<1>::m85);
    vtO.set(203, (void*)&M203); vtO.set(180, (void*)&M180); vtO.set(194, (void*)&M194); vtO.set(199, (void*)&M199);
    for (lab::MockVT* v : {&vtB, &vtFake}) { v->set(201, (void*)&M201); v->set(203, (void*)&M203f); v->set(195, (void*)&M195); }
    vtO.set(0, vtFake.slot);                                                    // a leaked "EBX" = obj's vtable pointer: its dword 0 is this fake vtable
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    alignas(16) uint8_t obj2[0x40];
    alignas(16) uint8_t blk2[0x200];
    alignas(16) uint8_t engine2[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(obj2, sizeof obj2);
    sc.add(blk2, sizeof blk2);
    sc.add(engine2, sizeof engine2);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.self = self; g_ch.blk2 = blk2; g_ch.obj2 = obj2; g_ch.vtSA = &vtSA; g_ch.vtSB = &vtSB;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, obj2, sizeof obj2);
        lab::fill(c.rng, blk2, sizeof blk2);
        lab::fill(c.rng, engine2, sizeof engine2);
        sys.fill(c.rng);
        lab::putp(blk2, 0x98, engine2);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);            // a mock may have switched the global to blk2 in the previous case
        lab::putp(self, 0, (c.rng.u32() & 1) ? (void*)vtSA.slot : (void*)vtSB.slot);
        lab::putp(obj, 0, vtO.slot);
        lab::putp(obj2, 0, vtB.slot);
        uint16_t w = 0;
        memcpy(&w, self + 0x55, 2);                                              // the unaligned word at this+0x55
        uint16_t id;
        switch (c.rng.below(6)) { case 0: id = (uint16_t)(w ^ 0x0100); break; case 1: id = (uint16_t)(w ^ 0x0001); break; case 2: id = (uint16_t)c.rng.u32(); break; default: id = w; }
        const uint32_t msg = (c.rng.u32() & 0xFFFF0000u) | id;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, msg, obj); }, [&] { return h2::impl::ZSHOTOBJ_vf087(self, nullptr, msg, obj); });
    }
}
