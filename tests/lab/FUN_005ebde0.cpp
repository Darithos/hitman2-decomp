// Differential test: FUN_005ebde0 (0x005EBDE0, __thiscall(out), RET 4) against the original code. this (a 0x4B00-byte block; vtable at +0, helper object pointer at +0x4A00) has a MockVT: slot 118 (no
// args), slot 119 / 120 (one stack argument each = the address of a stack length that the mock fills with 0..20 and the data pointer it returns: buffers A / B), the helper object (slot 0, one arg, the
// delete flag) is present or null. Direct callees (mocked, sites 0x005EBE2E 0x005EBE6B 0x005EBE75): 0x005D4FD0 (__cdecl, one arg = L0 + L1, returns the output buffer), 0x005F4400 (__cdecl free, one arg:
// logs A then B). The concatenated bytes land in the output buffer (compared by the Scene), the total length in *out, EAX = the buffer pointer (full).
// LIMIT: the real allocator / free / slots are not run; lengths up to 20 (multiple copy shapes: dword + byte tail).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ebde0.cpp"

namespace {
uint8_t *gA = nullptr, *gB = nullptr, *gOut = nullptr;
uint32_t __fastcall k0de0_s118(void* self, void*) { lab::rec(118, self); return lab::ret32(); }
uint32_t __fastcall k0de0_s119(void* self, void*, uint32_t* p) { lab::rec(119, self); *p = lab::ret32() % 21u; return (uint32_t)(uintptr_t)gA; }
uint32_t __fastcall k0de0_s120(void* self, void*, uint32_t* p) { lab::rec(120, self); *p = lab::ret32() % 21u; return (uint32_t)(uintptr_t)gB; }
uint32_t __cdecl k0de0_Alloc(uint32_t n) { lab::rec(0x005D4FD0, nullptr, n); return (uint32_t)(uintptr_t)gOut; }
uint32_t __cdecl k0de0_Free(uint32_t p) { lab::rec(0x005F4400, nullptr, p); return lab::ret32(); }
}

LAB_TEST(0x005EBDE0, 203, FUN_005ebde0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x005EBDE0;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&k0de0_Alloc);
    cm.mock(0x005F4400, (void*)&k0de0_Free);
    cm.sites({0x005EBE2E, 0x005EBE6B, 0x005EBE75});
    if (!cm.ok()) c.fail("call mocks not set up");
    static alignas(16) uint8_t self[0x4B00];
    alignas(16) uint8_t A[0x30], B[0x30], Out[0x60], Ho[0x20], outl[0x10];
    gA = A; gB = B; gOut = Out;
    lab::MockVT vt, vtH;
    vt.set(118, (void*)&k0de0_s118);
    vt.set(119, (void*)&k0de0_s119);
    vt.set(120, (void*)&k0de0_s120);
    vtH.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(A, sizeof A); sc.add(B, sizeof B); sc.add(Out, sizeof Out); sc.add(Ho, sizeof Ho); sc.add(outl, sizeof outl);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, A, sizeof A); lab::fill(c.rng, B, sizeof B); lab::fill(c.rng, Out, sizeof Out);
        lab::fill(c.rng, Ho, sizeof Ho); lab::fill(c.rng, outl, sizeof outl);
        lab::putp(self, 0, vt.slot);
        lab::putp(Ho, 0, vtH.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x4A00, 0); else lab::putp(self, 0x4A00, Ho);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, outl); }, [&] { return h2::impl::FUN_005ebde0(self, nullptr, reinterpret_cast<uint32_t*>(outl)); });
    }
}
