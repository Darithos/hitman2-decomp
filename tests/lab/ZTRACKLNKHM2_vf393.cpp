// Differential test: ZTRACKLNKHM2_vf393 (0x0050ACA0) against the original code. EAX is compared in full on every path.
// Global fixture: 0x006A8C64 (lab::SysIf, read twice). Mocks:
//  * 0x00422270 (engine -> embedded query object) returns a mock object `objQ` whose slot 34 (0x88, RET 8) logs the constant and writes the out slot (the original's one-dword stack slot) with 0 or a value;
//  * 0x00424330 returns the mock object `objG` or null; objG slot 171 (0x2AC, RET 8) is a naked EAX pass-through (sometimes returns its ENTRY EAX unchanged): the first call must have EAX =
//    the vtable pointer of objG, the second (r1 & 0xFFFF0000) | x87 status word;
//  * slot 297 of `this` (no args) logs.
// The float argument runs through boundary values (equal to the .rdata constant 0x0063B7F0, +-0, NaNs, ...); x87 flags are cleared before both runs (the status word reaches EAX).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf393.cpp"

namespace {
uint32_t __cdecl StubH(uint32_t id, uint32_t n, const uint32_t* a, uint32_t ecxv, uint32_t eaxv, uint32_t edxv);
// naked __thiscall mock with NARGS stack arguments (the callee pops NBYTES): StubH(id, nargs, &arg1, ecx, eax, edx) decides what is logged and returned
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
STUB(S34, 34, 2, 8)
STUB(S171, 171, 2, 8)
STUB(S297, 297, 0, 0)

void* g_objG = nullptr;
void* g_objQ = nullptr;
lab::Scene* g_sc = nullptr;
void* g_sys2 = nullptr;
uint32_t __cdecl StubH(uint32_t id, uint32_t /*n*/, const uint32_t* a, uint32_t ecxv, uint32_t eaxv, uint32_t /*edxv*/) {
    switch (id) {
        case 34: {                                                  // q.vf34(0x00688920, &slot): log the constant, write the slot (a stack address: never logged)
            lab::rec(34, (void*)(uintptr_t)ecxv, a[0]);
            const uint32_t r = lab::ret32();
            *(uint32_t*)(uintptr_t)a[1] = (r & 3) == 0 ? lab::ret32() | 1u : 0u;
            if (r & 4) g_sc->globalPtr(0x006A8C64, g_sys2, 0);     // the global is re-pointed: the original reads it a second time
            return lab::ret32();
        }
        case 171: {                                                 // obj.vf171(a, b): EAX pass-through variants
            lab::rec(171, (void*)(uintptr_t)ecxv, a[0], a[1]);
            lab::g_env.log.push_back(eaxv);                         // the EAX at the call is part of the evidence
            switch (lab::ret32() % 4) {
                case 0: return eaxv;
                case 1: return eaxv & 0xFFFFFF00u;
                case 2: return (eaxv & 0xFFFF0000u) | 0x1234u;
                default: return lab::ret32();
            }
        }
        default:                                                    // 297: logs only
            lab::rec(id, (void*)(uintptr_t)ecxv);
            return lab::ret32();
    }
}
uint32_t __fastcall M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    return (uint32_t)(uintptr_t)g_objQ;
}
uint32_t __fastcall M424330(void* self, void*, uint32_t a) {
    lab::rec(0x00424330, self, a);
    return (lab::ret32() & 3) ? (uint32_t)(uintptr_t)g_objG : 0u;
}
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }     // inline asm is not allowed inside a lambda
}

LAB_TEST(0x0050ACA0, 145, ZTRACKLNKHM2_vf393) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050ACA0;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x0050ACB0, 0x0050ACE9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    alignas(16) uint8_t objQ[0x40];
    alignas(16) uint8_t objG[0x40];
    lab::MockVT vtS, vtQ, vtG;
    vtS.set(297, (void*)&S297);
    vtQ.set(34, (void*)&S34);
    vtG.set(171, (void*)&S171);
    g_objG = objG;
    g_objQ = objQ;
    lab::SysIf sys, sys2;
    lab::Scene sc;
    g_sc = &sc;
    g_sys2 = sys2.blk;
    sc.add(self, sizeof self);
    sc.add(objQ, sizeof objQ);
    sc.add(objG, sizeof objG);
    sys.declare(sc);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    const uint32_t konst = lab::get32((const void*)0x0063B7F0, 0);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objQ, sizeof objQ);
        lab::fill(c.rng, objG, sizeof objG);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                        // reset every case (a mock may re-point it)
        lab::putp(self, 0, vtS.slot);
        lab::putp(objQ, 0, vtQ.slot);
        lab::putp(objG, 0, vtG.slot);
        const uint32_t geomRef = c.rng.u32();
        uint32_t f;
        switch (c.rng.below(6)) {
            case 0: f = konst; break;                                // equal: the second vf171 call
            case 1: f = konst ^ 0x80000000u; break;                  // +-0
            case 2: f = lab::specialF32(c.rng); break;               // NaNs, infinities, denormals
            case 3: f = konst; break;
            default: f = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); return original(self, geomRef, f); }, [&] { clearX87Flags(); return h2::impl::ZTRACKLNKHM2_vf393(self, nullptr, geomRef, f); });
    }
}
