// Differential test: ZTRACKLNKHM2_vf433 (0x0050CB70) against the original code. EAX (the winning id or 0) is compared in full.
// Global fixture: 0x006A8C64 (lab::SysIf), read once at the start, once per loop pass and once more at the end; mocks sometimes RE-POINT it to a second system interface (reset every case) so every read is
// visible in the ECX of the 0x00424330 mock. Mocks: slot 144 of the node object (string-keyed query: returns 0, the node object `objB`, or - as a naked EAX pass-through - the EAX it was called with, i.e.
// the system interface block itself, which is also a valid node: its +0x18 list pointer is set); list object slots 18 / 20 (iterator: they write the whole 12-byte out area the original has on the
// stack; slot 20 ends the iteration after a scripted number of items and returns random ids); direct 0x00424330 (always the item object `objI`: the original dereferences it); item slots 115 / 131 (AL),
// 128 (float in ST0 AND a scripted EAX, naked) and 129 (naked EAX pass-through that sometimes returns the key: the original compares the FULL EAX with the key), 132 (the final mark).
// Float arguments: the limit runs through the .rdata constant 0x0063B7F0, the initial minimum bits and random values; the item floats include NaN / infinity / denormal bit patterns.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf433.cpp"

namespace {
uint32_t __cdecl StubH(uint32_t id, uint32_t n, const uint32_t* a, uint32_t ecxv, uint32_t eaxv, uint32_t edxv);
#define STUB(NAME, ID, NARGS, NBYTES)  \
    __declspec(naked) void NAME() {    \
        __asm push edx                 \
        __asm push eax                 \
        __asm push ecx                 \
        __asm lea eax, [esp + 16]      \
        __asm push eax                 \
        __asm push NARGS               \
        __asm push ID                  \
        __asm call StubH               \
        __asm add esp, 24              \
        __asm ret NBYTES               \
    }
STUB(S144, 144, 2, 8)
STUB(S18, 18, 1, 4)
STUB(S20, 20, 1, 4)
STUB(S115, 115, 1, 4)
STUB(S131, 131, 0, 0)
STUB(S129, 129, 0, 0)
STUB(S132, 132, 1, 4)

lab::Scene* g_sc = nullptr;
void* g_sys2 = nullptr;
void* g_objB = nullptr;
void* g_objI = nullptr;
uint32_t g_iter = 0, g_n = 0, g_key = 0, g_f128 = 0, g_e128 = 0;
void Maybe() { if (lab::ret32() % 7 == 0) g_sc->globalPtr(0x006A8C64, g_sys2, 0); }
uint32_t Out(uint32_t eaxIn) {
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);
        case 3: return 0u;
        default: return lab::ret32();
    }
}
uint32_t FloatBits() {
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) return lab::specialF32(lab::g_env.ret);
    return (lab::ret32() & 0x807FFFFFu) | ((124u + lab::ret32() % 12u) << 23);        // normal floats, |x| < 2^12
}
uint32_t __cdecl StubH(uint32_t id, uint32_t /*n*/, const uint32_t* a, uint32_t ecxv, uint32_t eaxv, uint32_t /*edxv*/) {
    void* const self = (void*)(uintptr_t)ecxv;
    switch (id) {
        case 144: {
            lab::rec(144, self, a[0], a[1], eaxv);
            switch (lab::ret32() % 4) {
                case 0: return 0u;
                case 3: return eaxv;                                       // pass-through: the system interface block acts as the node
                default: return (uint32_t)(uintptr_t)g_objB;
            }
        }
        case 18: {                                                         // iterator init: writes the whole 12-byte area (not logged: a stack address)
            lab::rec(18, self);
            uint32_t* it = (uint32_t*)(uintptr_t)a[0];
            it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
            return lab::ret32();
        }
        case 20: {                                                         // iterator next: it[0] != 0 while items remain; returns the id
            lab::rec(20, self);
            uint32_t* it = (uint32_t*)(uintptr_t)a[0];
            it[0] = (g_iter++ < g_n) ? (lab::ret32() | 1u) : 0u;
            it[1] = lab::ret32(); it[2] = lab::ret32();
            Maybe();
            return lab::ret32();
        }
        case 115:
            lab::rec(115, self, a[0]);
            Maybe();
            return (lab::ret32() & 0xFFFFFF00u) | (lab::ret32() % 4 != 0 ? 1u : 0u);
        case 131:
            lab::rec(131, self);
            Maybe();
            return (lab::ret32() & 0xFFFFFF00u) | (lab::ret32() % 4 == 0 ? 1u : 0u);
        case 129:
            lab::rec(129, self, eaxv);                                     // the EAX at the call is the EAX the vf128 mock left
            Maybe();
            switch (lab::ret32() % 5) {
                case 0: return g_key;                                      // equal: the candidate is accepted (when its float is smaller)
                case 1: return g_key ^ (1u << (lab::ret32() % 32));        // differs in ONE bit: a partial compare would accept it
                default: return Out(eaxv);
            }
        default:                                                           // 132
            lab::rec(132, self, a[0]);
            return lab::ret32();
    }
}
void __cdecl H128(void* ecxv, uint32_t arg, uint32_t eaxv) {
    lab::rec(128, ecxv, arg, eaxv);                                        // the EAX at the call is part of the evidence (= this in the original)
    Maybe();
    g_f128 = FloatBits();
    g_e128 = lab::ret32();
}
__declspec(naked) void S128() {                                            // __thiscall(this arg), RET 4: float in ST0, EAX = a scripted value
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call H128
        add  esp, 12
        fld  dword ptr [g_f128]
        mov  eax, dword ptr [g_e128]
        ret  4
    }
}
uint32_t __fastcall M424330(void* self, void*, uint32_t a) { lab::rec(0x00424330, self, a); Maybe(); return (uint32_t)(uintptr_t)g_objI; }
}

LAB_TEST(0x0050CB70, 354, ZTRACKLNKHM2_vf433) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050CB70;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x0050CBF2, 0x0050CCB7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objN[0x40];       // the node object found in the engine (+0xAD8)
    alignas(16) uint8_t objB[0x40];       // a node returned by slot 144
    alignas(16) uint8_t lst[0x40];
    alignas(16) uint8_t objI[0x40];
    lab::MockVT vtN, vtL, vtI;
    vtN.set(144, (void*)&S144);
    vtL.set(18, (void*)&S18);
    vtL.set(20, (void*)&S20);
    vtI.set(115, (void*)&S115);
    vtI.set(131, (void*)&S131);
    vtI.set(128, (void*)&S128);
    vtI.set(129, (void*)&S129);
    vtI.set(132, (void*)&S132);
    g_objB = objB;
    g_objI = objI;
    lab::SysIf sys, sys2;
    lab::Scene sc;
    g_sc = &sc;
    g_sys2 = sys2.blk;
    sc.add(self, sizeof self);
    sc.add(objN, sizeof objN);
    sc.add(objB, sizeof objB);
    sc.add(lst, sizeof lst);
    sc.add(objI, sizeof objI);
    sys.declare(sc);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    const uint32_t konst = lab::get32((const void*)0x0063B7F0, 0);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objN, sizeof objN);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, lst, sizeof lst);
        lab::fill(c.rng, objI, sizeof objI);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                              // reset every case
        lab::putp(objN, 0, vtN.slot);
        lab::putp(lst, 0, vtL.slot);
        lab::putp(objI, 0, vtI.slot);
        lab::putp(sys.engine, 0xAD8, objN);
        lab::putp(sys2.engine, 0xAD8, objN);
        lab::putp(objB, 0x18, c.rng.below(8) ? (void*)lst : nullptr);      // the list of the node (null: the loop is skipped)
        lab::putp(sys.blk, 0x18, c.rng.below(8) ? (void*)lst : nullptr);   // the node may also be the system interface block (slot 144 pass-through)
        g_iter = 0;
        g_n = c.rng.below(5);
        const uint32_t key = c.rng.u32();
        g_key = key;
        uint32_t limit;
        switch (c.rng.below(6)) {
            case 0: limit = konst; break;                                  // equal to the constant: no second compare
            case 1: limit = 0x7E967699u; break;                            // the initial minimum
            case 2: limit = lab::specialF32(c.rng); break;
            case 3: limit = konst + 1; break;
            default: limit = (c.rng.u32() & 0x807FFFFFu) | ((124u + c.rng.below(12)) << 23); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { g_iter = 0; return original(self, key, limit); }, [&] { g_iter = 0; return h2::impl::ZTRACKLNKHM2_vf433(self, nullptr, key, limit); });
    }
}
