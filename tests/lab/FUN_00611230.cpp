// Differential test: FUN_00611230 (0x00611230, __thiscall RET 0x10 (pos, a, b, set)) against the original code. EAX compared in full.
// The contact set (0x200 bytes): count 0..6 (5 / 6 = the switch default; 4 = the null handler), contacts of 0x48 bytes at +0x10 whose byte +0x44 is 0 or 1.
// Mocks (callee arities from their own RET n; __fastcall mocks that log ECX): 0x0060FF40 (RET 0xC: logs the contact offset and a, b; one call in eight rewrites the
// set count to 0..4 so the switch value differs from the saved n), 0x00610690 (RET 0xC, its EAX is returned), 0x006109C0 (RET 0x10: logs whether its vector is pos
// itself, the three dwords behind it, the set and both indices, then writes three random dwords into it), 0x00610980 (RET 0xC: logs the same and returns AL 0 / 1 with
// junk above). Case 4: the global 0x006A8C88 (read through .rdata 0x006643D4) holds a NAKED mock handler (logs its entry EAX and ECX) or 0 (the INT3 executes in both
// runs; a vectored handler logs it and resumes after it). Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00611230.cpp"

namespace {
uint8_t* uif1230_set;
uint8_t* uif1230_pos;
uint32_t __fastcall uif1230_MFF40(void* ecx, void*, uint8_t* p, uint32_t a, uint32_t b) {
    lab::rec(0x0060FF40, ecx, (uint32_t)(p - uif1230_set), a, b);
    if (lab::ret32() % 8 == 0) lab::put32(uif1230_set, 0, lab::ret32() % 5);
    return lab::ret32();
}
uint32_t __fastcall uif1230_M0690(void* ecx, void*, uint8_t* p, uint8_t* s, uint32_t k) {
    lab::rec(0x00610690, ecx, p == uif1230_pos ? 1u : 0u, s, k);
    return lab::ret32();
}
uint32_t __fastcall uif1230_M09C0(void* ecx, void*, uint8_t* v, uint8_t* s, uint32_t i, uint32_t j) {
    lab::rec(0x006109C0, ecx, v == uif1230_pos ? 1u : 0u, lab::get32(v, 0), lab::get32(v, 4), lab::get32(v, 8), s, i, j);
    for (int k = 0; k < 12; k += 4) lab::put32(v, k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall uif1230_M0980(void* ecx, void*, uint8_t* v, uint8_t* s, uint32_t k) {
    lab::rec(0x00610980, ecx, v == uif1230_pos ? 1u : 0u, lab::get32(v, 0), lab::get32(v, 4), lab::get32(v, 8), s, k);
    return (lab::ret32() & 0xFFFFFF00u) | (lab::ret32() % 3 == 0 ? 1u : 0u);
}
void __cdecl uif1230_HH(uint32_t eaxIn, uint32_t ecxIn) { lab::rec(0x006A8C88, (void*)ecxIn, eaxIn); }
__declspec(naked) void uif1230_H() { __asm { push ecx
                                             push eax
                                             call uif1230_HH
                                             add  esp, 8
                                             mov  eax, 0x5A5A5A5A
                                             ret } }
volatile bool uif1230_armed = false;
LONG CALLBACK uif1230_Veh(EXCEPTION_POINTERS* e) {
    if (!uif1230_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xB3B3B3B3u, nullptr);
    e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x00611230, 506, FUN_00611230) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, void*);
    const Fn original = (Fn)0x00611230;
    lab::CallMocks cm;
    cm.mock(0x0060FF40, (void*)&uif1230_MFF40);
    cm.mock(0x00610690, (void*)&uif1230_M0690);
    cm.mock(0x006109C0, (void*)&uif1230_M09C0);
    cm.mock(0x00610980, (void*)&uif1230_M0980);
    cm.sites({0x0061125D, 0x00611285, 0x006112A0, 0x006112CE, 0x006112DD, 0x00611332, 0x00611341, 0x00611395, 0x006113A3});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, uif1230_Veh);
    uif1230_armed = true;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t pos[0x10];
    alignas(16) uint8_t set[0x200];
    uif1230_set = set; uif1230_pos = pos;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pos, sizeof pos);
    sc.add(set, sizeof set);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 6000; ++i) {
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)&uif1230_H);
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pos, sizeof pos);
        lab::fill(c.rng, set, sizeof set);
        uint32_t cnt = c.rng.below(7);
        if (c.rng.below(3) == 0) cnt = 3;
        lab::put32(set, 0, cnt);
        for (int k = 0; k < 6; ++k) set[0x10 + 0x48 * k + 0x44] = (uint8_t)(c.rng.below(2) ? 0 : 1 + c.rng.below(255));
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pos, a, b, set); },
                  [&] { return h2::impl::FUN_00611230(self, nullptr, pos, a, b, set); });
    }
    uif1230_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
