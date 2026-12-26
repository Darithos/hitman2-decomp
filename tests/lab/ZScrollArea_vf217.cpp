// Differential test: ZScrollArea_vf217 (0x004C1920): this.vf173(); arg = (float)(2*(float)[this->8 + 0x44]); ST0 = 0x0040C8E0(arg); tail call (E9 site 0x004C193D) to __ftol (0x005A145C).
// EAX (compared in all 32 bits) is the scripted result of the __ftol mock; the value in ST0 at the jump is logged as a double, so the FLD/FADD/FSTP argument sequence, the stdcall pop of 4 bytes and
// the fact that ST0 reaches __ftol unrounded (no float store in between) are all checked. Run at FNLAB_PC=24, 53 and 64.
//  * slot 173 of this (no args, result ignored): MockU32.
//  * 0x0040C8E0 (__stdcall(float), RET 4, float result in ST0 = FLD arg ; FSUB ; FRNDINT): NAKED stub that logs the argument bits, and returns arg * 1.5 + 0.3 as an unrounded x87 value in ST0
//    (not a float: if the reimplementation stored the result in a float before __ftol the logged value would differ).
//  * 0x005A145C (__ftol: value in ST0, plain RET): NAKED stub that pops ST0, logs it as a double and returns a scripted EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollArea_vf217.cpp"

namespace {
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }

const double kMul = 1.5;
const double kAdd = 0.3;

uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145C, nullptr, lo, hi);
    return lab::ret32();
}
__declspec(naked) void Mftol() {            // pops ST0 as a double, calls Hftol(lo, hi), returns its EAX; plain RET like __ftol
    __asm {
        sub  esp, 8
        fstp qword ptr [esp]
        push dword ptr [esp + 4]
        push dword ptr [esp + 4]
        call Hftol
        add  esp, 16
        ret
    }
}
void __cdecl Hc8e0(uint32_t bits) { lab::rec(0x0040C8E0, nullptr, bits); }
__declspec(naked) void M40C8E0() {          // __stdcall(float): ST0 = arg * 1.5 + 0.3, RET 4
    __asm {
        push dword ptr [esp + 4]
        call Hc8e0
        add  esp, 4
        fld  dword ptr [esp + 4]
        fmul qword ptr kMul
        fadd qword ptr kAdd
        ret  4
    }
}
} // namespace

LAB_TEST(0x004C1920, 34, ZScrollArea_vf217) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C1920;
    lab::CallMocks cm;
    cm.mock(0x0040C8E0, (void*)&M40C8E0);
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x004C1937, 0x004C193D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(173, (void*)&lab::MockU32<173>::fn);
    alignas(16) uint8_t self[0x40], obj[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 8, obj);
        lab::put32(obj, 0x44, c.rng.below(3) == 0 ? lab::specialF32q(c.rng) : lab::specialF32(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); return original(self); }, [&] { clearX87Flags(); return h2::impl::ZScrollArea_vf217(self, nullptr); });
    }
}
