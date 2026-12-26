// Differential test: ZExplosive_vf085 (0x005045B0) against the original code. Lab v2 + global fixture (g_pSysInterface via lab::SysIf; sys->0x38 is the clock) + entry EAX (the original is
// called through lab::EaxThunk with a random EAX) + x87 (FLD/FMUL of a float field, __ftol mocked).
//   direct calls (lab::CallMocks):
//     0x005A145C __ftol (cdecl, no stack args): pops ST0 with an 80-bit FSTP and logs the three dwords (the exact FMUL product, so the rounding / precision control and signalling-NaN
//                handling of the FLD+FMUL are compared bit for bit); returns a scripted full EAX.
//     0x00504750 / 0x00504C50 / 0x00504810 (__thiscall on the explosive, no stack args): NAKED pass-through mocks that log ECX and return a random EAX or, about a third of the time, their
//                ENTRY EAX unchanged (like a real callee that does not write EAX): the full-EAX comparison fails when the reimplementation does not preload EAX like the original.
//                They also sometimes rewrite a flag byte / dword of the object or the clock (the original re-reads them after every call).
//   virtual calls: `this` vtable slot 9 (no args); pool objects P (vtables A / B: A is 256-aligned so that EAX = vtable pointer has AL == 0, B has AL != 0; the pool objects themselves sit at
//   offsets 0 / 0x10 / 0x01 / 0x80 / 0xFF of 256-aligned blocks) with slots 180 and 177 (no args), 115, 186, 127 (one arg each, logged). All naked pass-throughs. The results of slot 9 / 180 / 177 are dereferenced by the original, so
//   "EAX unchanged" is only offered when EAX is a valid object (slot 9 at its first and second call: the vtable array of `this` doubles as an object whose dword 0 is a pool vtable; slots 180 / 177:
//   EAX = the receiver), and the pass-through is then the same value the original sees. Slot 180 sometimes returns null (the 0x5045F4 path without vf115).
//   Flags: b18 b19 b1a b1b b1d are 0 / 1 / 0x80 / 0xFF (AL tests), the clock sys->0x38 and this->0x32 / 0x2E are driven to <, ==, > and negative / zero values (signed compares).
// The x87 status word (TOP and the sticky exception flags) is compared after every case. Alias case (this+0x32 == the original's saved-ECX stack slot): see the header of the
// reimplementation; it is not driven (the original's pushes overwrite the object, which a C++ frame cannot copy).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/weapons/ZExplosive_vf085.cpp"

namespace {
struct World {
    uint8_t* self = nullptr;
    uint8_t* sysblk = nullptr;
    uint8_t* P[7] = {};
    void* tvt = nullptr;                                              // the vtable array of `this` (address)
} g_w;

__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }

uint32_t flagByte() {
    switch (lab::ret32() & 7) {
        case 0: case 1: case 2: return 0u;
        case 3: case 4: return 1u;
        case 5: return 0x80u;
        default: return 0xFFu;
    }
}
void Churn() {                                                        // rewrite something the original re-reads
    const uint32_t r = lab::ret32();
    if ((r & 7) != 0) return;
    switch ((r >> 4) % 8) {
        case 0: g_w.self[0x19] = static_cast<uint8_t>(flagByte()); break;
        case 1: g_w.self[0x18] = static_cast<uint8_t>(flagByte()); break;
        case 2: g_w.self[0x1B] = static_cast<uint8_t>(flagByte()); break;
        case 3: g_w.self[0x1A] = static_cast<uint8_t>(flagByte()); break;
        case 4: g_w.self[0x1D] = static_cast<uint8_t>(flagByte()); break;
        case 5: lab::put32(g_w.self, 0x32, lab::get32(g_w.sysblk, 0x38) + (lab::ret32() % 5) - 2); break;
        case 6: lab::put32(g_w.self, 0x2E, lab::get32(g_w.sysblk, 0x38) + (lab::ret32() % 5) - 2); break;
        default: lab::put32(g_w.sysblk, 0x38, lab::get32(g_w.sysblk, 0x38) + (lab::ret32() % 5) - 2); break;
    }
}
bool isObj(uint32_t p) {                                              // a valid object: a pool block or the vtable array of `this` (an object whose dword 0 is a pool vtable)
    if (p == static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_w.tvt))) return true;
    for (auto* o : g_w.P) if (p == static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o))) return true;
    return false;
}
uint32_t poolObj(uint32_t r) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_w.P[(r >> 4) % 7])); }

uint32_t __cdecl M5A() {                                              // __ftol: pops ST0 like the real one
    unsigned char b[12] = {};
    __asm {
        lea  eax, b
        fstp tbyte ptr [eax]
    }
    uint32_t w[3];
    memcpy(w, b, sizeof w);
    lab::rec(0x005A145C, nullptr, w[0], w[1], w[2]);
    return lab::ret32();
}
template <uint32_t ADDR> uint32_t __cdecl HD(void* self, uint32_t eaxIn) {      // the three direct callees: __thiscall, no args
    lab::rec(ADDR, self);
    Churn();
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) return eaxIn;
    if (ADDR == 0x00504750 && r % 3 == 1)                             // a result whose upper 24 bits are those of an odd-offset pool object: with AL = b1a == its low byte,
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_w.P[4 + ((r >> 4) % 3)])) & 0xFFFFFF00u;   // EAX at the vf9 call that follows IS that valid object
    return lab::ret32();
}
uint32_t __cdecl H504750(void* s, uint32_t e) { return HD<0x00504750>(s, e); }
uint32_t __cdecl H504C50(void* s, uint32_t e) { return HD<0x00504C50>(s, e); }
uint32_t __cdecl H504810(void* s, uint32_t e) { return HD<0x00504810>(s, e); }
__declspec(naked) void M504750() { __asm { push eax
                                          push ecx
                                          call H504750
                                          add  esp, 8
                                          ret } }
__declspec(naked) void M504C50() { __asm { push eax
                                          push ecx
                                          call H504C50
                                          add  esp, 8
                                          ret } }
__declspec(naked) void M504810() { __asm { push eax
                                          push ecx
                                          call H504810
                                          add  esp, 8
                                          ret } }

uint32_t __cdecl H9(void* self, uint32_t eaxIn) {                    // this.vf9(): returns a pool object (never null: dereferenced); EAX unchanged when EAX is the vtable array
    lab::rec(9, self);
    Churn();
    const uint32_t r = lab::ret32();
    if (r % 3 == 0 && isObj(eaxIn)) return eaxIn;
    return poolObj(r);
}
uint32_t __cdecl H180(void* self, uint32_t eaxIn) {                  // A.vf180(): EAX = ECX = the receiver
    lab::rec(180, self);
    Churn();
    const uint32_t r = lab::ret32();
    if (r % 4 == 0 && isObj(eaxIn)) return eaxIn;
    if (r % 4 == 1) return 0u;
    return poolObj(r);
}
uint32_t __cdecl H177(void* self, uint32_t eaxIn) {                  // A2.vf177(): result dereferenced: never null
    lab::rec(177, self);
    Churn();
    const uint32_t r = lab::ret32();
    if (r % 3 == 0 && isObj(eaxIn)) return eaxIn;
    return poolObj(r);
}
uint32_t __cdecl H115(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(115, self, arg);
    Churn();
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? eaxIn : ((lab::ret32() & 0xFFFFFF00u) | lab::retBool());
}
uint32_t __cdecl H186(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(186, self, arg);
    Churn();
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? eaxIn : lab::ret32();
}
uint32_t __cdecl H127(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(127, self, arg);
    Churn();
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? eaxIn : lab::ret32();
}
__declspec(naked) void S9() { __asm { push eax
                                      push ecx
                                      call H9
                                      add  esp, 8
                                      ret } }
__declspec(naked) void S180() { __asm { push eax
                                        push ecx
                                        call H180
                                        add  esp, 8
                                        ret } }
__declspec(naked) void S177() { __asm { push eax
                                        push ecx
                                        call H177
                                        add  esp, 8
                                        ret } }
__declspec(naked) void S115() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        call H115
                                        add  esp, 12
                                        ret  4 } }
__declspec(naked) void S186() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        call H186
                                        add  esp, 12
                                        ret  4 } }
__declspec(naked) void S127() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        call H127
                                        add  esp, 12
                                        ret  4 } }
}

LAB_TEST(0x005045B0, 281, ZExplosive_vf085) {
    typedef uint32_t(__thiscall * Fn)(void*);                         // plain RET
    lab::EaxThunk th(0x005045B0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005A145C, (void*)&M5A);
    cm.mock(0x00504750, (void*)&M504750);
    cm.mock(0x00504C50, (void*)&M504C50);
    cm.mock(0x00504810, (void*)&M504810);
    cm.sites({0x0050460C, 0x0050465F, 0x005046AE, 0x005046BC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(256) static lab::MockVT xvtA;                             // 256-aligned: the low byte of its address is 0
    static lab::MockVT xvtB;
    static lab::MockVT tvt;
    for (lab::MockVT* v : {&xvtA, &xvtB}) {
        v->set(180, (void*)&S180);
        v->set(177, (void*)&S177);
        v->set(115, (void*)&S115);
        v->set(186, (void*)&S186);
        v->set(127, (void*)&S127);
    }
    tvt.set(9, (void*)&S9);
    tvt.set(0, xvtA.slot);                                            // the vtable array doubles as an object (a returned `EAX unchanged` of slot 9)
    if ((reinterpret_cast<uintptr_t>(xvtA.slot) & 0xFFu) != 0) c.fail("xvtA is not 256-aligned");
    if ((reinterpret_cast<uintptr_t>(xvtB.slot) & 0xFFu) == 0) c.fail("xvtB happens to be 256-aligned");
    alignas(256) static uint8_t pool[7][0x200];
    static const unsigned kOff[7] = {0, 0, 0x10, 0x10, 0x01, 0x80, 0xFF};      // low bytes of the pool objects (0x01 / 0x80 / 0xFF can equal a flag byte)
    for (int k = 0; k < 7; ++k) g_w.P[k] = pool[k] + kOff[k];
    g_w.tvt = tvt.slot;
    alignas(16) uint8_t self[0x80];
    g_w.self = self;
    lab::SysIf sys;
    g_w.sysblk = sys.blk;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& p : pool) sc.add(p, sizeof p);
    sys.declare(sc);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 7; ++k) { lab::fill(c.rng, pool[k], sizeof pool[k]); lab::putp(g_w.P[k], 0, (k & 1) ? xvtB.slot : xvtA.slot); }
        sys.fill(c.rng);
        lab::putp(self, 0, tvt.slot);
        self[0x19] = static_cast<uint8_t>(c.rng.below(5) < 3 ? 0u : flagByte());
        self[0x18] = static_cast<uint8_t>(c.rng.below(4) == 0 ? 0u : flagByte() | 1u);
        self[0x1B] = static_cast<uint8_t>(flagByte());
        self[0x1A] = static_cast<uint8_t>(flagByte());
        self[0x1D] = static_cast<uint8_t>(flagByte());
        const uint32_t clock = (c.rng.below(6) == 0) ? c.rng.u32() : (c.rng.below(5) + 100u);      // mostly small numbers (the compares are signed)
        lab::put32(sys.blk, 0x38, clock);
        auto rel = [&](uint32_t base) {                                // a value around the clock: below / equal / above, or arbitrary / zero / negative
            switch (c.rng.below(9)) {
                case 0: return base - 1u;
                case 1: case 2: return base;
                case 3: return base + 1u;
                case 4: return 0u;
                case 5: return 0xFFFFFFFFu;
                case 6: return 0x80000000u;
                case 7: return c.rng.u32();
                default: return base + 1u - (c.rng.below(3));
            }
        };
        lab::put32(self, 0x32, rel(clock));
        lab::put32(self, 0x2E, rel(clock));
        lab::put32(self, 0x26, lab::specialF32(c.rng));
        const uint32_t k = c.rng.u32();
        Fnclex();
        uint32_t swO = 0, swM = 0;
        c.eq32(FpuSw() & 0x3800, 0, "x87 TOP before");
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Fnclex(); th.set(k); const uint32_t r = original(self); swO = FpuSw(); return r; },
                  [&] { Fnclex(); const uint32_t r = h2::impl::ZExplosive_vf085(self, k); swM = FpuSw(); return r; });
        c.eq32(swO, swM, "x87 status word after (TOP / exception flags)");
    }
}
