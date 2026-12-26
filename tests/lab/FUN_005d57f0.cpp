// Differential test: FUN_005d57f0 (0x005D57F0, `__stdcall(a)`) against the original code.
//  * `a` is a block with the fields +0x16 (an unaligned dword, zero half of the time) and +0x1A (the handle).
//  * g_pSysInterface (0x006A8C64; the .rdata constant 0x006643D8 holds its address) is the ready-made fixture lab::SysIf; the engine object at sys+0x98 is the receiver ECX of the pointer call.
//  * The .rdata function pointer 0x006643E4 (real value 0x00424330 = GeomRefToPtr: __thiscall, ONE stack argument, `RET 4`) is patched with a mock (the way tests/lab/FUN_0041ba80.cpp patches an
//    IAT slot) that logs ECX and the handle and returns a pointer to one of three result blocks or NULL. The real function never runs.
//  * Each result block has [0x10] = NULL or one of two sub-objects; a sub-object has [0x1C] = zero or non-zero and a mock vtable whose slot 0 is a NAKED pass-through (no stack argument) that
//    sometimes returns its entry EAX (= the sub-object's vtable pointer) unchanged, sometimes writes only AL, sometimes all of EAX: the full EAX is compared on every path.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_005d57f0.cpp"

namespace {
struct RdataPatch {
    uintptr_t slot; uint32_t old;
    RdataPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~RdataPatch() { memcpy((void*)slot, &old, 4); }
};
uint32_t __cdecl M0_H(void* self, uint32_t eaxIn) {
    lab::rec(0, self);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M0() { __asm push eax __asm push ecx __asm call M0_H __asm add esp, 8 __asm ret }
} // namespace

LAB_TEST(0x005D57F0, 60, FUN_005d57f0) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x005D57F0;
    RdataPatch patch(0x006643E4, (void*)&lab::MockPtr<0x006643E4, uint32_t>::fn);
    lab::MockVT vtE;
    vtE.set(0, (void*)&M0);
    lab::SysIf sys;
    alignas(16) uint8_t arg[0x40];
    alignas(16) uint8_t resA[0x40], resB[0x40], resC[0x40];
    alignas(16) uint8_t subA[0x40], subB[0x40];
    lab::g_retPtrs = {resA, resB, resC, nullptr};
    lab::Scene sc;
    sc.add(arg, sizeof arg);
    sc.add(resA, sizeof resA);
    sc.add(resB, sizeof resB);
    sc.add(resC, sizeof resC);
    sc.add(subA, sizeof subA);
    sc.add(subB, sizeof subB);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, arg, sizeof arg);
        lab::fill(c.rng, resA, sizeof resA);
        lab::fill(c.rng, resB, sizeof resB);
        lab::fill(c.rng, resC, sizeof resC);
        lab::fill(c.rng, subA, sizeof subA);
        lab::fill(c.rng, subB, sizeof subB);
        lab::putp(subA, 0, vtE.slot);
        lab::putp(subB, 0, vtE.slot);
        if (c.rng.coin()) lab::put32(arg, 0x16, 0);                       // the field that selects the early return
        lab::put32(resA, 0x10, 0);                                       // no sub-object
        lab::putp(resB, 0x10, subA);
        lab::putp(resC, 0x10, subB);
        lab::put32(subA, 0x1C, c.rng.coin() ? 0u : c.rng.u32() | 1u);    // zero / non-zero
        lab::put32(subB, 0x1C, c.rng.coin() ? 0u : c.rng.u32() | 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(arg); }, [&] { return h2::impl::FUN_005d57f0(nullptr, nullptr, arg); });
    }
    lab::g_retPtrs.clear();
}
