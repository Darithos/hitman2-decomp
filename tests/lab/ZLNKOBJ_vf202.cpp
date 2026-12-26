// Differential test: ZLNKOBJ_vf202 (0x0047D3D0) against the original code. Lab v2: the two direct calls are mocked (tests/lab/callmock.h).
//  * 0x005C2BE0 (identity matrix) writes the 9 dwords at this+0x81 with scripted values;
//  * 0x005C3B90 (quaternion -> matrix, fastcall ecx = matrix, edx = quaternion) is a NAKED mock: like the real routine it never writes EAX (so the function's EAX on that path is the
//    vf3 result), it logs the 4 quaternion dwords BY VALUE (the 16-byte local lives on the stack) and writes the 9 matrix dwords;
//  * vf3 of the object at this+0x5C (5 stack arguments) writes the whole 12-byte vector at this+0xA5 and the whole 16-byte quaternion slot, and returns a scripted EAX.
// The full EAX is compared on every path (early refusal, idx != 0, tmpl+4 == 0.0, vf3 path).
//
// EAX at the vf3 call (review fix, eax audit): the original calls it with EAX = the object's vtable pointer (`mov eax,[ecx]`) and its result reaches the RET (`mov al,1`). Some classes'
// slot 3 return without writing EAX, which hands that vtable pointer back. The slot-3 mock is therefore a NAKED pass-through stub (the EAX at the call is handed to a handler): about
// one call in four it returns WITHOUT touching EAX, one in four writes only AL, the rest return a full scripted EAX. The full 32-bit EAX is compared, so a plain C++ call (EAX =
// whatever the compiler held) is detected. (The real 0x005C3B90 never writes EAX; its naked mock above reproduces that.)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf202.cpp"

namespace {
uint32_t __fastcall M5C2BE0(void* mat, void*) {
    lab::rec(0x005C2BE0, mat);
    for (int k = 0; k < 9; ++k) lab::put32(mat, 4 * k, lab::ret32());
    return lab::ret32();
}
void __cdecl H5C3B90(void* mat, const uint32_t* q) {
    lab::rec(0x005C3B90, mat, q[0], q[1], q[2], q[3]);
    for (int k = 0; k < 9; ++k) lab::put32(mat, 4 * k, lab::ret32());
}
__declspec(naked) void M5C3B90() {          // __fastcall(ecx = matrix, edx = quaternion), RET 0, EAX untouched
    __asm {
        push eax
        push edx
        push ecx
        call H5C3B90
        add  esp, 8
        pop  eax
        ret
    }
}
// slot 3 of the object at this+0x5C (RET 0x14): args (a2, 1, pos, quat, t). eaxIn = the EAX the caller had at the call.
uint32_t __cdecl H3(void* objself, uint32_t eaxIn, const uint32_t* a) {
    uint8_t* const pos = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(a[2]));
    uint32_t* const quat = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a[3]));
    lab::rec(3, objself, a[0], a[1], a[2], a[4]);
    for (int k = 0; k < 3; ++k) lab::put32(pos, 4 * k, lab::ret32());
    for (int k = 0; k < 4; ++k) quat[k] = lab::ret32();
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;                                                   // bare ret: the caller's EAX (the vtable pointer) comes back
    case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);          // only AL written
    default: return lab::ret32();                                           // EAX fully written
    }
}
__declspec(naked) void Slot3() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H3
        add  esp, 12
        ret  0x14
    }
}
} // namespace

LAB_TEST(0x0047D3D0, 248, ZLNKOBJ_vf202) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, int32_t, void*);
    const Fn original = (Fn)0x0047D3D0;
    lab::MockVT vt, vtObj;
    vt.set(170, (void*)&lab::MockU32<170>::fn);
    vt.set(198, (void*)&lab::MockU32<198, uint32_t, uint32_t>::fn);
    vtObj.set(3, (void*)&Slot3);
    lab::CallMocks cm;
    cm.mock(0x005C2BE0, (void*)&M5C2BE0);
    cm.mock(0x005C3B90, (void*)&M5C3B90);
    cm.sites({0x0047D48C, 0x0047D4A3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    alignas(16) uint8_t tbl[4 * 24];
    alignas(16) uint8_t ntmpl[2][0x40];
    alignas(16) uint8_t tmpl[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(tbl, sizeof tbl);
    sc.add(ntmpl[0], sizeof ntmpl[0]);
    sc.add(ntmpl[1], sizeof ntmpl[1]);
    sc.add(tmpl, sizeof tmpl);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, tbl, sizeof tbl);
        lab::fill(c.rng, ntmpl[0], sizeof ntmpl[0]);
        lab::fill(c.rng, ntmpl[1], sizeof ntmpl[1]);
        lab::fill(c.rng, tmpl, sizeof tmpl);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x1C, tbl);
        lab::putp(self, 0x5C, obj);
        lab::putp(obj, 0, vtObj.slot);
        for (int n = 0; n < 4; ++n) lab::putp(tbl, n * 24 + 0x14, ntmpl[c.rng.below(2)]);
        for (int n = 0; n < 2; ++n) lab::put32(ntmpl[n], 0x14, c.rng.below(10) < 7 ? (lab::get32(ntmpl[n], 0x14) | 0x800u) : (lab::get32(ntmpl[n], 0x14) & ~0x800u));
        lab::put32(tmpl, 0x14, c.rng.below(4) != 0 ? (lab::get32(tmpl, 0x14) | 0x400u) : (lab::get32(tmpl, 0x14) & ~0x400u));
        const uint32_t pick = c.rng.below(10);
        lab::put32(tmpl, 0x4, pick < 2 ? 0x00000000u : pick == 2 ? 0x80000000u : pick == 3 ? 0x7FC00000u : lab::specialF32(c.rng));    // +0, -0, NaN, others
        if (c.rng.below(10) < 3) lab::put32(tmpl, 0x10, 0);
        const int32_t idx = c.rng.below(100) < 45 ? 0 : static_cast<int32_t>(1 + c.rng.below(3));
        const uint32_t unusedArg = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unusedArg, a2, idx, tmpl); },
                  [&] { return h2::impl::ZLNKOBJ_vf202(self, nullptr, unusedArg, a2, idx, tmpl); });
    }
}
