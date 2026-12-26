// Differential test: FUN_00531a80 (0x00531A80, ECX = id, plain RET, no stack argument) against the original code. g_pSysInterface (lab::SysIf) + 0x1704 -> a table object (own MockVT) whose slot 29 (0x74,
// one stack argument, RET 4 assumed) returns an entry array: a NAKED pass-through mock (callee-EAX rule) that logs the call (ECX, the argument, the entry EAX) and returns either the entry EAX (when it is a
// valid pointer: g_pSysInterface or the vtable pointer, so the original's `mov ecx,[eax]` stays in readable memory) or a pointer from g_retPtrs (entry arrays of 12-byte entries {name, x, y}; nullptr entries
// only in the 0x42 mode, where the original tests the result). ids: high word 0x42 / 0 / 1 / 2 / a pointer into one of the static entry arrays (hi > 2), low word 0..6. EAX = pointer into the array
// (arr + 12*j) or 0, compared in full.
// LIMIT: the real slot-29 routine is not run; the receiver class of the table object is unknown.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_00531a80.cpp"

namespace {
uint32_t __cdecl k1a80_S29(uint32_t eaxIn, void* ecxIn, uint32_t arg) {
    lab::rec(29, ecxIn, arg, eaxIn);
    const uint32_t v = lab::ret32();
    if ((v % 5) == 0 && eaxIn >= 0x10000u) return eaxIn;
    return (uint32_t)(uintptr_t)lab::retPtr();
}
// entry stack: [esp] = return, [esp+4] = the one argument; callee pops it (RET 4)
__declspec(naked) void k1a80_S29n() { __asm { push dword ptr [esp + 4]
                                              push ecx
                                              push eax
                                              call k1a80_S29
                                              add  esp, 12
                                              ret  4 } }
alignas(16) uint8_t g_ent[4][0x40];            // static: their addresses (0x2000xxxx) have a high word > 2 and != 0x42
}

LAB_TEST(0x00531A80, 250, FUN_00531a80) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, void*);
    const Fn original = (Fn)0x00531A80;
    alignas(16) uint8_t tobj[0x20];
    lab::MockVT vt;
    vt.set(29, (void*)&k1a80_S29n);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(tobj, sizeof tobj);
    for (auto& e : g_ent) sc.add(e, sizeof e);
    sys.declare(sc);
    static const uint32_t his[] = {0x42, 0, 1, 2, 0x4242 /* placeholder: pointer mode */};
    for (int i = 0; i < 8000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, tobj, sizeof tobj);
        for (auto& e : g_ent) {
            lab::fill(c.rng, e, sizeof e);
            const uint32_t m = c.rng.below(5);                                     // 0..4 entries then a zero name pointer
            for (uint32_t k = 0; k < 5; ++k) lab::put32(e, k * 12, k < m ? (0x1000u + 4u * k + (c.rng.u32() & 0xFF0000u)) : 0u);
        }
        lab::putp(sys.blk, 0x1704, tobj);
        lab::putp(tobj, 0, vt.slot);
        const uint32_t mode = c.rng.below(5);
        lab::g_retPtrs.clear();
        for (auto& e : g_ent) lab::g_retPtrs.push_back(e);
        if (mode == 0) { lab::g_retPtrs.push_back(nullptr); lab::g_retPtrs.push_back(nullptr); }
        uint32_t id;
        const uint32_t lo = c.rng.below(7);
        if (mode == 4) id = (uint32_t)(uintptr_t)g_ent[c.rng.below(4)]; else id = (his[mode] << 16) | lo;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(id, nullptr); }, [&] { return h2::impl::FUN_00531a80(id, nullptr); });
    }
}
