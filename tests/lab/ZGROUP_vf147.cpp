// Differential test: ZGROUP_vf147 (0x0043F260): lazily create the list object at the field this+0x44 (allocator 0x004DFA10 + constructor 0x005ADE50, both mocked direct calls: sites
// 0x0043F286 / 0x0043F2A4), then (existing list only) `if (!list->vf10(a1)) list->vf1(a1)` (vtable +0x28 / +0x04, 1 stack argument each; the creation path calls only vf1) and return the result of the last call.
//   * the two slots are NAKED pass-through mocks with the real targets' convention (__thiscall, RET 4) that log ECX and the argument. vf10 answers 0, its ENTRY EAX (= the vtable pointer in
//     the original), a random value, or the entry EAX with its low byte cleared; vf1 returns its ENTRY EAX (= 0 after a zero vf10 result, = the constructor result on the creation path) or a random value: the full
//     EAX is compared, so the reimplementation has to preload EAX exactly like the original for both calls (the callee-EAX rule);
//   * the list pointer is present half of the time (the creation path then runs with the constructor mock returning one of two list objects with different vtables);
//   * NULL ALLOCATION (separate loop): the original stores 0 in this+0x44 and dereferences it at `mov edx,[ecx]` (a crash in the game too; page 0 cannot be mapped in the lab). The
//     ORIGINAL is run under a vectored handler that, on the access violation, redirects it to its own epilogue (0x0043F2D8, same stack depth), the REIMPLEMENTATION under __try. What is
//     compared on that path is the call log and the memory writes up to the fault (the allocator call, the store of 0); the return value is not comparable (both fault).
//   The MSVC 6 exception frame of the original (fs:[0]) is real in the original and absent in the reimplementation.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf147.cpp"

namespace {
alignas(16) uint8_t g_allocBlk[0x40];
bool g_nullAlloc = false;
bool g_armed = false;

uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    const uint32_t r = lab::ret32();
    return g_nullAlloc ? 0u : (uint32_t)(uintptr_t)g_allocBlk + (r & 0u);
}
uint32_t __cdecl H10(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(10u, self, a1);
    const uint32_t r = lab::ret32();
    switch (r & 3u) {
    case 0: return 0u;
    case 1: return eaxIn;
    case 2: return lab::ret32() | 1u;
    default: return eaxIn & 0xFFFFFF00u;
    }
}
__declspec(naked) void Mock10() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H10
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H1(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(1u, self, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock1() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H1
        add  esp, 12
        ret  4
    }
}
LONG CALLBACK AvVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    const DWORD eip = e->ContextRecord->Eip;
    if (eip >= 0x0043F260 && eip < 0x0043F2EB) { e->ContextRecord->Eip = 0x0043F2D8; return EXCEPTION_CONTINUE_EXECUTION; }
    return EXCEPTION_CONTINUE_SEARCH;
}
bool RunMineCatch(void* self, uint32_t a1, uint32_t* out) {
    __try {
        *out = h2::impl::ZGROUP_vf147(self, nullptr, a1);
        return true;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        return false;
    }
}
} // namespace

LAB_TEST(0x0043F260, 139, ZGROUP_vf147) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0043F260;
    void* const veh = AddVectoredExceptionHandler(1, AvVeh);
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005ADE50, (void*)&lab::MockPtr<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.sites({0x0043F286, 0x0043F2A4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    for (lab::MockVT* v : {&vtA, &vtB}) { v->set(10, (void*)&Mock10); v->set(1, (void*)&Mock1); }
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t listA[0x40];
    alignas(16) uint8_t listB[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(listA, sizeof listA);
    sc.add(listB, sizeof listB);
    sc.add(g_allocBlk, sizeof g_allocBlk);
    lab::g_retPtrs = {listA, listB};
    // null allocation: both sides fault at the dereference of the stored 0
    g_nullAlloc = true;
    for (int i = 0; i < 300; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 0x44, 0);
        const uint32_t a1 = c.rng.u32();
        const uint32_t seed = c.rng.u32();
        sc.save();
        lab::g_env.reset(seed);
        g_armed = true;
        lab::Orig(c, [&] { return original(self, a1); });
        g_armed = false;
        const std::vector<uint32_t> logO = lab::g_env.log;
        sc.keepOrig();
        lab::g_env.reset(seed);
        uint32_t m = 0;
        const bool survived = RunMineCatch(self, a1, &m);
        c.eq32(0u, survived ? 1u : 0u, "the reimplementation faults at the null list like the original");
        c.eqLog(logO, lab::g_env.log);
        sc.compare(c, "post-state (null allocation)");
    }
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, listA, sizeof listA);
        lab::fill(c.rng, listB, sizeof listB);
        lab::fill(c.rng, g_allocBlk, sizeof g_allocBlk);
        lab::putp(listA, 0, vtA.slot);
        lab::putp(listB, 0, vtB.slot);
        switch (c.rng.below(4)) {
        case 0: lab::put32(self, 0x44, 0); break;                // creation path (the constructor mock hands out listA / listB)
        case 1: lab::put32(self, 0x44, 0); break;
        case 2: lab::putp(self, 0x44, listA); break;
        default: lab::putp(self, 0x44, listB); break;
        }
        const uint32_t a1 = c.rng.u32();
        g_nullAlloc = false;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZGROUP_vf147(self, nullptr, a1); });
    }
    g_nullAlloc = false;
    lab::g_retPtrs.clear();
    RemoveVectoredExceptionHandler(veh);
}
