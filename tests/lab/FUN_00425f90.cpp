// Differential test: FUN_00425f90 (0x00425F90, __stdcall(stream), RET 4) against the original code. Global fixture 0x006A8C64 (g_pSysInterface) -> block whose +0x98 holds the engine object, whose
// +8 holds the list ("iterator") object (null in some cases: the dump is then only the 0xF tag and the terminator). Stream slots: 2 (MockVoid, one argument) and 4 (NAKED pass-through: logs the
// four bytes it is asked to write and whether its entry EAX is the vtable pointer, returns the entry EAX unchanged / AL only / everything); list slots: 18 (begin: writes the 12-byte iterator area,
// first dword non-zero 2 times in 3) and 20 (NAKED: next, writes the iterator area, first dword zero 1 time in 3 so the loop ends; returns a random value, or its entry EAX when that is the
// vtable pointer: the call inside the loop). The iterator area pointer is a stack address in both runs: the mocks log only whether it is the same pointer as the first one seen, and the
// entry EAX of slot 20 as a code (vtable / the iterator pointer / other) because the first call of the original enters with EAX = the iterator pointer.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_00425f90.cpp"

namespace {
const void* g_f5Iter = nullptr;
uint32_t g_f5ItVt = 0, g_f5StmVt = 0;
void F5Write(void* ptr) {
    uint32_t* p = static_cast<uint32_t*>(ptr);
    p[0] = (lab::ret32() % 3 == 0) ? 0u : (lab::ret32() | 1u);
    p[1] = lab::ret32();
    p[2] = lab::ret32();
}
uint32_t __fastcall F5Mock18(void* self, void*, void* ptr) {
    lab::rec(18, self);
    g_f5Iter = ptr;
    F5Write(ptr);
    return lab::ret32();
}
uint32_t __cdecl F5H20(uint32_t eaxIn, void* self, void* ptr) {
    lab::rec(20, self, ptr == g_f5Iter ? 1u : 0u, eaxIn == g_f5ItVt ? 1u : (eaxIn == (uint32_t)(uintptr_t)ptr ? 2u : 3u));
    F5Write(ptr);
    const uint32_t x = lab::ret32();
    return (eaxIn == g_f5ItVt && (x & 1u)) ? eaxIn : x;
}
__declspec(naked) void F5M20() { __asm { push dword ptr [esp + 4]
                                         push ecx
                                         push eax
                                         call F5H20
                                         add  esp, 12
                                         ret  4 } }
uint32_t __cdecl F5H4(uint32_t eaxIn, void* self, void* ptr, uint32_t n) {
    lab::rec(4, self, n, eaxIn == g_f5StmVt ? 1u : 0u);
    for (uint32_t i = 0; i < n && i < 16; ++i) lab::rec(0x4B, nullptr, static_cast<uint8_t*>(ptr)[i]);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void F5M4() { __asm { push dword ptr [esp + 8]
                                        push dword ptr [esp + 8]
                                        push ecx
                                        push eax
                                        call F5H4
                                        add  esp, 16
                                        ret  8 } }
}

LAB_TEST(0x00425F90, 162, FUN_00425f90) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x00425F90;
    lab::MockVT stmVt, itVt;
    stmVt.set(2, (void*)&lab::MockVoid<2, uint32_t>::fn);
    stmVt.set(4, (void*)&F5M4);
    itVt.set(18, (void*)&F5Mock18);
    itVt.set(20, (void*)&F5M20);
    g_f5StmVt = (uint32_t)(uintptr_t)stmVt.slot;
    g_f5ItVt = (uint32_t)(uintptr_t)itVt.slot;
    alignas(16) uint8_t stm[0x40];
    alignas(16) uint8_t itObj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(stm, sizeof stm);
    sc.add(itObj, sizeof itObj);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, stm, sizeof stm);
        lab::fill(c.rng, itObj, sizeof itObj);
        sys.fill(c.rng);
        lab::putp(stm, 0, stmVt.slot);
        lab::putp(itObj, 0, itVt.slot);
        lab::putp(sys.engine, 8, c.rng.below(5) == 0 ? nullptr : (void*)itObj);
        g_f5Iter = nullptr;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(stm); }, [&] { return h2::impl::FUN_00425f90(nullptr, nullptr, stm); });
    }
}
