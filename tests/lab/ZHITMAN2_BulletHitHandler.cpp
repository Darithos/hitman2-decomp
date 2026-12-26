// Differential test: ZHITMAN2_BulletHitHandler (0x0051AA50) against the original code. Lab v2 + global fixture 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h). The FULL EAX is compared; the original is called through an
// EaxThunk (entry EAX is returned when this+0x440 has bit 0x40000).
//   0x00422270 -> com;  com slot 34 (0x0068CA18, &v) RET 8: NAKED pass-through mock, writes v (1 in half of the cases) and returns its ENTRY EAX (= com) / only AL / a full EAX; (EAX at the exit: (r34 & ~0xFF) | this+0xD45)
//   0x00424330 (sys+0x98, id) -> one of: the shooter, THIS (the original then returns it), the victim, null (MockPtr over a shared list)
//   victim slot 203 (no args): NAKED pass-through mock: returns its entry EAX (= the victim's vtable pointer; the test's vtable doubles as a valid object, see below), another mock object, or 0
//   entity slot 34 (&vec3), RET 4, writes 12 bytes;  0x005C1E00 (ECX = &A, EDX = &B), float in ST0 (specials without signalling NaNs): logs A, B and their offset (frame layout) BY VALUE
//   helper slot 207 (victim, float bits) RET 8: returns a FLOAT IN ST0 (specials without signalling NaNs);  0x005A145C (the CRT __ftol: NAKED, pops ST0, logs it as a double) -> a random int (FILD / FSTP int->float conversion);  0x0051ABE0 (this, f, p+0x28, p+0xC, 0) RET 16 -> random full EAX
// The mock vtable `vtAll` has dword 0 pointing at a second mock table, so that the vtable pointer itself (a value the original may hand back in EAX) is a valid mock OBJECT whose slot 207 can be called.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/weapons/ZHITMAN2_BulletHitHandler.cpp"

namespace {
uint8_t* g_com = nullptr;
uint8_t* g_objC = nullptr;
uint32_t __fastcall M422270(void* self, void*) { lab::rec(0x00422270, self); return (uint32_t)(uintptr_t)g_com; }
uint32_t mix(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return lab::ret32() & 0xFFFFFF00u;                             // AL = 0, junk above
        case 2: return (lab::ret32() & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);  // only AL written
        default: return lab::ret32();
    }
}
uint32_t __cdecl H34c(void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(34, ecxv, a[0]);
    *reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a[1])) = (lab::ret32() & 1) ? 1u : lab::ret32();
    return mix(eaxIn);
}
__declspec(naked) void M34c() {                                                // __thiscall, 2 stack args (RET 8)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H34c
        add  esp, 12
        ret  8
    }
}
uint32_t __cdecl H203(void* ecxv, uint32_t eaxIn) {
    lab::rec(203, ecxv);
    switch (lab::ret32() % 3) {                                                // never a half-written pointer: the original dereferences a non-zero result
        case 0: return eaxIn;
        case 1: return (uint32_t)(uintptr_t)g_objC;
        default: return 0u;
    }
}
__declspec(naked) void M203() {                                                // __thiscall, no stack args (RET)
    __asm {
        push eax
        push ecx
        call H203
        add  esp, 8
        ret
    }
}
uint32_t __fastcall S34v(void* self, void*, uint32_t* out) {
    lab::rec(34, self);
    for (int k = 0; k < 3; ++k) out[k] = lab::ret32();
    return lab::ret32();
}
float __fastcall M5C1E00(const uint32_t* A, const uint32_t* B) {
    lab::rec(0x005C1E00, nullptr, (uint32_t)((const uint8_t*)A - (const uint8_t*)B));
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(A[k]);
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(B[k]);
    const uint32_t bits = lab::specialF32q(lab::g_env.ret);
    float f;
    memcpy(&f, &bits, 4);
    return f;
}
float __fastcall S207(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(207, self, a, b);
    const uint32_t bits = lab::specialF32q(lab::g_env.ret);
    float f;
    memcpy(&f, &bits, 4);
    return f;
}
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
}

LAB_TEST(0x0051AA50, 345, ZHITMAN2_BulletHitHandler) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    lab::EaxThunk th(0x0051AA50);
    const Fn original = th.as<Fn>();
    typedef uint32_t U;
    lab::MockVT vtAll, vtInner, vtCom;
    vtAll.set(0, (void*)vtInner.slot);                                         // dword 0 of the table: makes &vtAll.slot a valid object
    vtAll.set(34, (void*)&S34v);
    vtAll.set(203, (void*)&M203);
    vtAll.set(207, (void*)&S207);
    vtInner.set(207, (void*)&S207);
    vtCom.set(34, (void*)&M34c);
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, U>::fn);
    cm.mock(0x005C1E00, (void*)&M5C1E00);
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.mock(0x0051ABE0, (void*)&lab::MockU32<0x0051ABE0, U, U, U, U>::fn);
    cm.sites({0x0051AA74, 0x0051AABD, 0x0051AAE4, 0x0051AB5E, 0x0051AB77, 0x0051AB9A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xE00];
    alignas(16) uint8_t hit[0x20];
    alignas(16) uint8_t pblk[0x40];
    alignas(16) uint8_t com[0x40];
    alignas(16) uint8_t entA[0x40];
    alignas(16) uint8_t objB[0x40];
    alignas(16) uint8_t objC[0x40];
    g_com = com; g_objC = objC;
    lab::g_retPtrs = {entA, self, objB, nullptr, entA, objB};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(hit, sizeof hit);
    sc.add(pblk, sizeof pblk);
    sc.add(com, sizeof com);
    sc.add(entA, sizeof entA);
    sc.add(objB, sizeof objB);
    sc.add(objC, sizeof objC);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, hit, sizeof hit);
        lab::fill(c.rng, pblk, sizeof pblk);
        lab::fill(c.rng, com, sizeof com);
        lab::fill(c.rng, entA, sizeof entA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, objC, sizeof objC);
        sys.fill(c.rng);
        lab::putp(self, 0, vtAll.slot);
        lab::putp(com, 0, vtCom.slot);
        lab::putp(entA, 0, vtAll.slot);
        lab::putp(objB, 0, vtAll.slot);
        lab::putp(objC, 0, vtAll.slot);
        lab::putp(hit, 0, pblk);
        if (c.rng.below(6) == 0) lab::put32(self, 0x440, lab::get32(self, 0x440) | 0x40000u); else lab::put32(self, 0x440, lab::get32(self, 0x440) & ~0x40000u);
        if (c.rng.below(3) == 0) self[0xD45] = 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, hit); }, [&] { return h2::impl::ZHITMAN2_BulletHitHandler(self, k, hit); });
    }
}
