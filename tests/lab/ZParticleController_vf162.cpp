// Differential test: ZParticleController_vf162 (0x00447830) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x98 = the helper object, the ECX of 0x00422270).
// Direct call 0x00422270 (no args) is mocked: it returns the "scene com" object, whose vtable slot 33 is a NAKED mock (2 stack args: name pointer, out-float pointer): it logs the initial value of the
// out float (the original zeroes it first) and the name pointer, writes the float (0.0 / -0.0 / moderate / large / negative / NaN / infinity / random) or leaves it alone, and returns either its entry EAX
// unchanged or a random value - the status-word path returns the upper 16 bits of that EAX (so the reimplementation must preload EAX = the com object like the original). this+0x6E points at an object
// whose +0xD8 points at the 128-dword table (random ARGB values; the test compares the table afterwards). __ftol (0x005A145C) is NOT mocked (real code on both sides: truncating FISTP, low dword); the x87
// TOP field and exception flags afterwards are compared; run also at FNLAB_PC=24/53/64. The two stack arguments of the function are ignored by the original.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZParticleController_vf162.cpp"

namespace {
__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }
uint32_t floatFor(lab::Rng& r) {
    uint32_t u;
    switch (r.below(8)) {
        case 0: return 0x00000000u;
        case 1: return 0x80000000u;
        case 2: return lab::specialF32(r);
        case 3: { float f = r.f(-3.0f, 3.0f); memcpy(&u, &f, 4); return u; }
        case 4: { float f = r.f(0.0f, 3.0f); memcpy(&u, &f, 4); return u; }
        case 5: { float f = r.f(0.0f, 1.0f); memcpy(&u, &f, 4); return u; }
        case 6: { float f = r.f(-1.0e6f, 1.0e6f); memcpy(&u, &f, 4); return u; }
        default: return r.u32();
    }
}
uint32_t __cdecl H33(void* ecxv, uint32_t eaxIn, const void* name, void* outp) {
    lab::rec(33, ecxv, name, lab::get32(outp, 0));
    const uint32_t r = lab::ret32();
    if (r & 2) lab::put32(outp, 0, floatFor(lab::g_env.ret));
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M33() {                                     // __thiscall(ecx, 2 stack args), RET 8: H33(ecx, eax, name, out)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H33
        add  esp, 16
        ret  8
    }
}
}

LAB_TEST(0x00447830, 275, ZParticleController_vf162) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00447830;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x100];
    alignas(16) uint8_t table[0x200];
    alignas(16) uint8_t comObj[0x40];
    lab::g_retPtrs.assign({(void*)comObj});
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.sites({0x00447841});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT comVt;
    comVt.set(33, (void*)&M33);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(table, sizeof table);
    sc.add(comObj, sizeof comObj);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, table, sizeof table);
        lab::fill(c.rng, comObj, sizeof comObj);
        sys.fill(c.rng);
        lab::putp(comObj, 0, comVt.slot);
        lab::putp(self, 0x6E, obj);                                // unaligned
        lab::putp(obj, 0xD8, table);
        if (c.rng.below(3) == 0) {                                 // a table with many extreme / boundary bytes
            for (int k = 0; k < 128; ++k) {
                uint32_t v = c.rng.u32();
                if (c.rng.below(2)) v &= 0xFF0000FFu;
                if (c.rng.below(4) == 0) v |= 0x00FFFF00u;
                lab::put32(table, 4 * k, v);
            }
        }
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        Fnclex();
        uint32_t swO = 0, swM = 0;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Fnclex(); const uint32_t r = original(self, a1, a2); swO = FpuSw(); return r; },
                  [&] { Fnclex(); const uint32_t r = h2::impl::ZParticleController_vf162(self, nullptr, a1, a2); swM = FpuSw(); return r; });
        c.eq32(swO, swM, "x87 status word after (TOP / exception flags)");
    }
    lab::g_retPtrs.clear();
}
