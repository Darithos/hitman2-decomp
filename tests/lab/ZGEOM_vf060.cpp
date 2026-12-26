// Differential test: ZGEOM_vf060 (0x0043D440, RET 8): obj = 0x00422810(eng, a1, this, 0) (mocked, site 0x0043D46D, answers a scripted object or 0); obj->vf31(this); this.vf17();
// lazily create the child list [this+0x10]+8 (allocator 0x004DFA10 + constructor 0x005ADE50, sites 0x0043D4A6 / 0x0043D4C4); then, through the pointer global 0x006A8C58 (an allocator-like mock
// object), `g->vf7(obj)` (+0x1C, EAX = the vtable pointer at the call): non-zero -> arg = 0; zero -> if the function pointer [g+8] is set and lo <= obj < hi (lo = [g+0xC], hi = [g+0x10], unsigned)
// arg = fn(ECX = obj) (a COMPUTED call `call eax`), else arg = [obj-4] (when zero first g->vf41(obj) (+0xA4), then re-read); finally [[this+0x10]+8]->vf1(arg) and this.vf65(obj, a2)
// (+0x104, args obj, a2); return obj (EAX = obj on the success path, 0 when 0x00422810 returned 0).
//   * slot 7 of g is a NAKED pass-through (RET 4) that answers 0, its ENTRY EAX (= the vtable pointer of g in the original: the test is on the WHOLE EAX), a random non-zero value or the entry EAX with
//     its low byte cleared; the function pointer is a NAKED pass-through that logs ECX and returns its ENTRY EAX (= the function pointer itself) half of the time: the full EAX that becomes the vf1
//     argument is compared through the log;
//   * the range check is swept at its boundaries (lo == obj, hi == obj, lo == obj+1, hi == obj+1, random) and with a null function pointer; [obj-4] is zero a third of the time;
//   * NULL ALLOCATION (separate loop, run first so it is traced): the original stores 0 in [[this+0x10]+8] and dereferences it at `mov edx,[ecx]` (0x0043D525; page 0 cannot be mapped); the ORIGINAL
//     runs under a vectored handler that redirects the access violation to its epilogue (0x0043D53B, same stack depth), the REIMPLEMENTATION under __try. Compared on that path: the call log and the
//     memory up to the fault (everything before the vf1 call incl. the computed-call / vf7 logic); the return value is not comparable.
//   The MSVC 6 exception frame of the original (fs:[0]) is real in the original and absent in the reimplementation.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf060.cpp"

namespace {
alignas(16) uint8_t g_allocBlk[0x40];
alignas(16) uint8_t g_obj[0x100];
bool g_nullAlloc = false;
bool g_armed = false;
uint32_t g_esi = 0;

uint32_t __fastcall M422810(void* eng, void*, uint32_t a1, uint32_t self, uint32_t zero) {
    lab::rec(0x00422810u, eng, a1, self, zero);
    lab::ret32();
    return g_esi;
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    lab::ret32();
    return g_nullAlloc ? 0u : (uint32_t)(uintptr_t)g_allocBlk;
}
uint32_t __cdecl H7(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(7u, self, a1);
    const uint32_t r = lab::ret32();
    switch (r & 3u) {
    case 0: return 0u;
    case 1: return eaxIn;
    case 2: return lab::ret32() | 1u;
    default: return eaxIn & 0xFFFFFF00u;
    }
}
__declspec(naked) void Mock7() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H7
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl HFn(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x0F0F0F0Fu, ecxv);
    const uint32_t r = lab::ret32();
    switch (r & 3u) {
    case 0: return eaxIn;
    case 1: return eaxIn & 0xFFFFFF00u;
    default: return lab::ret32();
    }
}
__declspec(naked) void FnMock() {      // __thiscall-like function pointer: ECX = obj, no stack argument, EAX = the pointer itself at the call
    __asm {
        push eax
        push ecx
        call HFn
        add  esp, 8
        ret
    }
}
LONG CALLBACK AvVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    const DWORD eip = e->ContextRecord->Eip;
    if (eip >= 0x0043D440 && eip < 0x0043D550) { e->ContextRecord->Eip = 0x0043D53B; return EXCEPTION_CONTINUE_EXECUTION; }
    return EXCEPTION_CONTINUE_SEARCH;
}
bool RunMineCatch(void* self, uint32_t a1, uint32_t a2, uint32_t* out) {
    __try {
        *out = h2::impl::ZGEOM_vf060(self, nullptr, a1, a2);
        return true;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        return false;
    }
}
} // namespace

LAB_TEST(0x0043D440, 272, ZGEOM_vf060) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043D440;
    void* const veh = AddVectoredExceptionHandler(1, AvVeh);
    lab::CallMocks cm;
    cm.mock(0x00422810, (void*)&M422810);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005ADE50, (void*)&lab::MockPtr<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.sites({0x0043D46D, 0x0043D4A6, 0x0043D4C4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtObj, vtListA, vtListB, vtG;
    vtSelf.set(17, (void*)&lab::MockU32<17>::fn);
    vtSelf.set(65, (void*)&lab::MockU32<65, uint32_t, uint32_t>::fn);
    vtObj.set(31, (void*)&lab::MockU32<31, uint32_t>::fn);
    vtListA.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    vtListB.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    vtG.set(7, (void*)&Mock7);
    vtG.set(41, (void*)&lab::MockU32<41, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t blk[0x20];
    alignas(16) uint8_t listA[0x40];
    alignas(16) uint8_t listB[0x40];
    alignas(16) uint8_t g58[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    sc.add(listA, sizeof listA);
    sc.add(listB, sizeof listB);
    sc.add(g_allocBlk, sizeof g_allocBlk);
    sc.add(g_obj, sizeof g_obj);
    sys.declare(sc);
    sc.globalPtr(0x006A8C58, g58, sizeof g58);
    lab::g_retPtrs = {listA, listB};
    auto setup = [&](bool creation) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, listA, sizeof listA);
        lab::fill(c.rng, listB, sizeof listB);
        lab::fill(c.rng, g58, sizeof g58);
        lab::fill(c.rng, g_allocBlk, sizeof g_allocBlk);
        lab::fill(c.rng, g_obj, sizeof g_obj);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x10, blk);
        lab::putp(listA, 0, vtListA.slot);
        lab::putp(listB, 0, vtListB.slot);
        lab::putp(g58, 0, vtG.slot);
        lab::putp(g_obj, 0x20, vtObj.slot);                                  // obj = g_obj + 0x20 (so that [obj-4] is readable)
        lab::putp(blk, 8, creation ? nullptr : (c.rng.u32() & 1 ? (void*)listA : (void*)listB));
        g_esi = (uint32_t)(uintptr_t)(g_obj + 0x20);
        const uint32_t esi = g_esi;
        // the range check and the function pointer
        lab::put32(g58, 8, c.rng.below(4) == 0 ? 0u : (uint32_t)(uintptr_t)&FnMock);
        uint32_t lo, hi;
        switch (c.rng.below(7)) {
        case 0: lo = esi - 8; hi = esi + 8; break;
        case 1: lo = esi; hi = esi + 1; break;
        case 2: lo = esi + 1; hi = esi + 16; break;          // lo > obj: out
        case 3: lo = esi - 16; hi = esi; break;               // hi == obj: out
        case 4: lo = esi; hi = esi; break;
        case 5: lo = 0; hi = 0xFFFFFFFFu; break;
        default: lo = c.rng.u32(); hi = c.rng.u32(); break;
        }
        lab::put32(g58, 0x0C, lo);
        lab::put32(g58, 0x10, hi);
        if (c.rng.below(3) == 0) lab::put32(g_obj, 0x1C, 0);                      // [obj-4] == 0
    };
    // null allocation: both sides fault at the dereference of the stored 0
    g_nullAlloc = true;
    for (int i = 0; i < 300; ++i) {
        setup(true);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        const uint32_t seed = c.rng.u32();
        sc.save();
        lab::g_env.reset(seed);
        g_armed = true;
        lab::Orig(c, [&] { return original(self, a1, a2); });
        g_armed = false;
        const std::vector<uint32_t> logO = lab::g_env.log;
        sc.keepOrig();
        lab::g_env.reset(seed);
        uint32_t m = 0;
        const bool survived = RunMineCatch(self, a1, a2, &m);
        c.eq32(0u, survived ? 1u : 0u, "the reimplementation faults at the null list like the original");
        c.eqLog(logO, lab::g_env.log);
        sc.compare(c, "post-state (null allocation)");
    }
    g_nullAlloc = false;
    for (int i = 0; i < 7000; ++i) {
        setup(c.rng.below(3) == 0);
        if (c.rng.below(12) == 0) g_esi = 0;                                      // 0x00422810 found nothing: return 0
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZGEOM_vf060(self, nullptr, a1, a2); });
    }
    lab::g_retPtrs.clear();
    RemoveVectoredExceptionHandler(veh);
}
