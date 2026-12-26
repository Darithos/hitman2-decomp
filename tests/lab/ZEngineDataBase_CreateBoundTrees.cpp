// Differential test: ZEngineDataBase_CreateBoundTrees (0x0041FEB0) against the original code. Global fixtures: 0x006A8C64 (g_pSysInterface, lab::SysIf: engine object at sys+0x98 holds the
// geometry list object at +0xAD8; sys+0x18A0 -> a block whose +0x1C is the tree sink object) and 0x006A8C58 (the allocator object, a Scene::globalPtr).
// Mock objects (all vtable mocks):
//   allocator: slot 17 (+0x44, 1 arg), naked, sometimes returns its ENTRY EAX unchanged (the vtable pointer): that becomes `mark` / the return value.
//   list:      slot 185 (+0x2E4, 1 arg), slot 21 (+0x54, 1 arg: logs the content of the cursor cell it was given, writes the next element pointer or 0).
//   element +0x54 objects: slot 187 (+0x2EC, AL result), slot 196 (+0x310, 1 arg, naked: returns a pointer from a pool (a buffer whose first dword is -1, or not) or its entry EAX = the vtable pointer).
//   sink:      slot 20 (+0x50, 1 arg, naked: pool pointer or the entry EAX = the SYSTEM-INTERFACE pointer; ends with the -1 buffer), slot 17 (+0x44, 2 args).
// Direct call mocked: 0x005BDB40 (__thiscall RET 4, AL random). The cursor is a stack cell of each side, so the list mock logs its CONTENT. Full EAX compared: the original returns the allocator
// call's result, so a reimplementation that does not preload EAX diverges when the mock returns without writing EAX.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_CreateBoundTrees.cpp"

namespace {
alignas(16) uint8_t g_pbuf[2][0x20];
alignas(16) uint8_t g_elems[4][0x80];
struct St { uint32_t k = 0, n = 0, sinkCalls = 0, sinkPass = 0; } g_s;
uint32_t __cdecl HAlloc(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a1) {
    lab::rec(id, ecxv, a1);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void MAlloc17() { __asm { push dword ptr [esp + 4]
                                            push 17
                                            push eax
                                            push ecx
                                            call HAlloc
                                            add  esp, 16
                                            ret  4 } }
uint32_t __fastcall MNext(void* ecxv, void*, uint32_t cur) {                                 // list slot 21: the cursor cell is a stack cell
    uint32_t* const cell = reinterpret_cast<uint32_t*>(cur);
    lab::rec(21, ecxv, *cell);
    *cell = (g_s.k + 1 < g_s.n) ? (uint32_t)(uintptr_t)g_elems[g_s.k + 1] : 0u;
    ++g_s.k;
    return lab::ret32();
}
uint32_t __cdecl H196(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a1) {
    lab::rec(id, ecxv, a1, eaxIn == *reinterpret_cast<uint32_t*>(ecxv) ? 1u : 0u);              // entry EAX == the object's vtable pointer
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                                              // returns without writing EAX (a valid pointer: the vtable)
    return (uint32_t)(uintptr_t)g_pbuf[(r >> 2) & 1];
}
__declspec(naked) void M196() { __asm { push dword ptr [esp + 4]
                                        push 196
                                        push eax
                                        push ecx
                                        call H196
                                        add  esp, 16
                                        ret  4 } }
uint32_t __cdecl H20(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a1) {
    lab::rec(id, ecxv, a1, eaxIn);                                                               // entry EAX = the system-interface pointer (same value in both runs)
    ++g_s.sinkCalls;
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0 && g_s.sinkPass < 2) { ++g_s.sinkPass; return eaxIn; }                      // returns without writing EAX
    if ((r & 3) == 1 && g_s.sinkCalls < 4) return (uint32_t)(uintptr_t)g_pbuf[0];
    return (uint32_t)(uintptr_t)g_pbuf[1];                                                       // [0] == -1: ends the loop
}
__declspec(naked) void M20() { __asm { push dword ptr [esp + 4]
                                       push 20
                                       push eax
                                       push ecx
                                       call H20
                                       add  esp, 16
                                       ret  4 } }
} // namespace

LAB_TEST(0x0041FEB0, 306, ZEngineDataBase_CreateBoundTrees) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041FEB0;
    lab::CallMocks cm;
    cm.mock(0x005BDB40, (void*)&lab::MockBool<0x005BDB40, uint32_t>::fn);
    cm.sites({0x0041FF33});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB00], ibuf[0x40], listObj[0x40], o54[4][0x40], fl[4][0x40], sinkObj[0x40], a18a0[0x40], allocObj[0x40];
    lab::MockVT vtAlloc, vtList, vtO54, vtSink;
    vtAlloc.set(17, (void*)&MAlloc17);
    vtList.set(185, (void*)&lab::MockU32<185, uint32_t>::fn);
    vtList.set(21, (void*)&MNext);
    vtO54.set(187, (void*)&lab::MockBool<187>::fn);
    vtO54.set(196, (void*)&M196);
    vtSink.set(20, (void*)&M20);
    vtSink.set(17, (void*)&lab::MockU32<17, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ibuf, sizeof ibuf);
    sc.add(listObj, sizeof listObj);
    sc.add(g_elems, sizeof g_elems);
    sc.add(o54, sizeof o54);
    sc.add(fl, sizeof fl);
    sc.add(g_pbuf, sizeof g_pbuf);
    sc.add(sinkObj, sizeof sinkObj);
    sc.add(a18a0, sizeof a18a0);
    sys.declare(sc);
    sc.globalPtr(0x006A8C58, allocObj, sizeof allocObj);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ibuf, sizeof ibuf);
        lab::fill(c.rng, listObj, sizeof listObj);
        lab::fill(c.rng, g_elems, sizeof g_elems);
        lab::fill(c.rng, o54, sizeof o54);
        lab::fill(c.rng, fl, sizeof fl);
        lab::fill(c.rng, g_pbuf, sizeof g_pbuf);
        lab::fill(c.rng, sinkObj, sizeof sinkObj);
        lab::fill(c.rng, a18a0, sizeof a18a0);
        lab::fill(c.rng, allocObj, sizeof allocObj);
        sys.fill(c.rng);
        lab::putp(allocObj, 0, vtAlloc.slot);
        lab::putp(listObj, 0, vtList.slot);
        lab::putp(sinkObj, 0, vtSink.slot);
        lab::putp(sys.engine, 0xAD8, listObj);
        lab::putp(sys.blk, 0x18A0, a18a0);
        lab::putp(a18a0, 0x1C, sinkObj);
        lab::put32(g_pbuf[0], 0, c.rng.u32() == 0xFFFFFFFFu ? 0u : (c.rng.u32() & 0x7FFFFFFFu));   // not -1
        lab::put32(g_pbuf[1], 0, 0xFFFFFFFFu);
        g_s.n = c.rng.below(5);
        lab::put32(listObj, 8, g_s.n ? (uint32_t)(uintptr_t)g_elems[0] : 0u);
        for (int k = 0; k < 4; ++k) {
            lab::putp(o54[k], 0, vtO54.slot);
            lab::putp(o54[k], 0xC, fl[k]);
            lab::putp(g_elems[k], 0x54, c.rng.below(4) ? (void*)o54[k] : nullptr);
            lab::put32(fl[k], 0x23, c.rng.coin() ? (c.rng.u32() | 0x100000u) : (c.rng.u32() & ~0x100000u));
        }
        lab::putp(self, 0xAE8, ibuf);
        lab::put32(ibuf, 0, c.rng.below(4) ? (c.rng.u32() | 1u) : 0u);
        lab::put32(ibuf, 0x10, c.rng.below(3) ? 0xFFFFFFFFu : c.rng.u32() & 0x7FFFFFFFu);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_s.k = 0; g_s.sinkCalls = 0; g_s.sinkPass = 0; return original(self); },
                  [&] { g_s.k = 0; g_s.sinkCalls = 0; g_s.sinkPass = 0; return h2::impl::ZEngineDataBase_CreateBoundTrees(self, nullptr); });
    }
}
