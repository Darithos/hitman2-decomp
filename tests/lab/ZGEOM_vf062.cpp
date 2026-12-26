// Differential test: ZGEOM_vf062 (0x0043D610, RET 8): search the child list [[this+0x10]+8] for an item with a non-zero [e+0x28] (iterator slots 18 / 20 / 17 of the list), or create the
// event (0x004222A0) and register it; then this->vf65 and the optional pool bookkeeping through the pointer global 0x006A8C58 (g->vf7 / function pointer [g+8] / g->vf41, as in ZGEOM_vf060).
// Lab v2 + global fixtures (g_pSysInterface through the SysIf fixture, 0x006A8C58 a pointer global to a mock "pool" object).
//   * Mocked directly: 0x0040D7D0 (__thiscall, logs a normalised ECX: a stack address is logged as a marker, since slot 20 may hand back its entry EAX = &local), 0x004DFA10 (__cdecl, a block or
//     NULL), 0x005ADE50 (list A / list B), 0x004222A0 (the new event, RET 4). Virtual: this slots 17 / 65, list slots 18 / 20 / 17 / 1, g slots 7 / 41.
//   * list slots 18 / 17 / 20 write all 12 bytes of the iterator local (first dword zero about 45% of the time: the loop runs 0, 1 or many times); slot 20 is a NAKED pass-through returning its
//     ENTRY EAX (= the address of the local, normalised in the log) half of the time; g slot 7 is a naked pass-through (entry EAX = [this+0x10] resp. the vtable pointer) that answers 0, the
//     entry EAX, a random non-zero value or the entry EAX with the low byte cleared; the function pointer [g+8] is a naked pass-through that returns its entry EAX (= itself) half of the time.
//     vf65, vf7 and the function pointer MUTATE the object (this+0x10 switched between two blocks, [block+0x10] changed or zeroed): every re-read after a call must see the new value.
//   * items: a pool of three items (one may sit INSIDE the system interface block at sys+0x20, so item+0x18 == sys+0x38: the `cmp edx,ecx; jz` alias case); [item+0x28] and [item-4] are zero
//     a third of the time; lo/hi of the range check are swept around a random pool item (== / +-1 / full range / random) and [g+8] is NULL a quarter of the time.
//   * flags (first argument) are random, bit 3 (0x8) set half of the time; only a1 & 0x118 counts.
//   * NULL ALLOCATION (separate loop, run first so it is traced): the original stores 0 in [[this+0x10]+8] and dereferences it later (every continuation reads [X]; page 0 cannot be
//     mapped): the ORIGINAL runs under a vectored handler that redirects the access violation to its epilogue (0x0043D810, same stack depth), the REIMPLEMENTATION under __try. Compared on
//     that path: the call log and the memory up to the fault; the return value is not comparable.
//   The MSVC 6 exception frame of the original (fs:[0]) is real in the original and absent in the reimplementation.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf062.cpp"

namespace {
alignas(16) uint8_t g_allocBlk[0x40];
alignas(16) uint8_t g_itm[3][0x80];
uint8_t* g_pool[3];
alignas(16) uint8_t g_self[0x40];
alignas(16) uint8_t g_blkA[0x40];
alignas(16) uint8_t g_blkB[0x40];
alignas(16) uint8_t g_ys[4][0x10];
bool g_nullAlloc = false;
bool g_armed = false;

uint32_t Norm(const void* p) {                                             // stack addresses differ between the two runs: log a marker instead
    const NT_TIB* tib = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    const uint8_t* b = static_cast<const uint8_t*>(p);
    if (b >= static_cast<const uint8_t*>(tib->StackLimit) && b < static_cast<const uint8_t*>(tib->StackBase)) return 0x57AC57ACu;
    return (uint32_t)(uintptr_t)p;
}
uint32_t NormV(uint32_t v) { return Norm((const void*)(uintptr_t)v); }

// called from the mocks: changes memory the original re-reads (not in the null-allocation loop: it must fault). `late` = after the original's `test [m+0x10]` check: the final store
// [[[this+0x10]+0x10]] = val then dereferences the re-read pointer unchecked, so a late mutation never leaves a null there (the original would write to page 0).
void Mutate(bool late) {
    const uint32_t r = lab::ret32();
    if (g_nullAlloc) return;
    uint8_t* const blks[2] = {g_blkA, g_blkB};
    switch (r % 7) {
    case 0: case 1: {
        uint8_t* t = blks[r % 7];
        if (late && lab::get32(t, 0x10) == 0) lab::putp(t, 0x10, g_ys[(r >> 8) & 3]);
        lab::putp(g_self, 0x10, t);
        break;
    }
    case 2: { uint8_t* cur = (uint8_t*)(uintptr_t)lab::get32(g_self, 0x10); lab::putp(cur, 0x10, g_ys[(r >> 8) & 3]); break; }
    case 3: { uint8_t* cur = (uint8_t*)(uintptr_t)lab::get32(g_self, 0x10); if (late) lab::putp(cur, 0x10, g_ys[(r >> 8) & 3]); else lab::put32(cur, 0x10, 0); break; }
    default: break;
    }
}

uint32_t __fastcall M65(void* self, void*, uint32_t esi, uint32_t a2) {
    lab::rec(65, self, esi, a2);
    Mutate(false);
    return lab::ret32();
}
template <unsigned SLOT> uint32_t __fastcall MIter(void* self, void*, uint32_t* p) {   // writes all 12 bytes of the iterator local
    lab::rec(SLOT, self);
    for (int i = 0; i < 3; ++i) p[i] = lab::ret32();
    if (lab::ret32() % 100 < 45) p[0] = 0; else p[0] |= 1;
    return lab::ret32();
}
uint32_t __cdecl H20(void* self, uint32_t eaxIn, uint32_t* p) {
    lab::rec(20, self);
    for (int i = 0; i < 3; ++i) p[i] = lab::ret32();
    if (lab::ret32() % 100 < 55) p[0] |= 1; else p[0] = 0;
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock20() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H20
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H7(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(7u, self, a1);
    Mutate(true);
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
    Mutate(true);
    const uint32_t r = lab::ret32();
    switch (r & 3u) {
    case 0: return eaxIn;
    case 1: return eaxIn & 0xFFFFFF00u;
    default: return lab::ret32();
    }
}
__declspec(naked) void FnMock() {      // `call eax`: ECX = item, no stack argument, EAX = the pointer itself at the call
    __asm {
        push eax
        push ecx
        call HFn
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M40D7D0(void* ecxv, void*) {
    lab::rec(0x0040D7D0u, (const void*)(uintptr_t)NormV((uint32_t)(uintptr_t)ecxv));
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) return 0u;
    return (uint32_t)(uintptr_t)g_pool[(r / 3) % 3];
}
uint32_t __fastcall M4222A0(void* eng, void*, uint32_t self) {
    lab::rec(0x004222A0u, eng, self);
    lab::ret32();
    return (uint32_t)(uintptr_t)g_pool[0];
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    lab::ret32();
    return g_nullAlloc ? 0u : (uint32_t)(uintptr_t)g_allocBlk;
}
LONG CALLBACK AvVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    const DWORD eip = e->ContextRecord->Eip;
    if (eip >= 0x0043D610 && eip < 0x0043D825) { e->ContextRecord->Eip = 0x0043D810; return EXCEPTION_CONTINUE_EXECUTION; }
    return EXCEPTION_CONTINUE_SEARCH;
}
bool RunMineCatch(void* self, uint32_t a1, uint32_t a2, void** out) {
    __try {
        *out = h2::impl::ZGEOM_vf062(self, nullptr, a1, a2);
        return true;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        return false;
    }
}
} // namespace

LAB_TEST(0x0043D610, 534, ZGEOM_vf062) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043D610;
    void* const veh = AddVectoredExceptionHandler(1, AvVeh);
    lab::CallMocks cm;
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005ADE50, (void*)&lab::MockPtr<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.mock(0x004222A0, (void*)&M4222A0);
    cm.sites({0x0043D67A, 0x0043D719, 0x0043D737, 0x0043D75B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtListA, vtListB, vtG;
    vtSelf.set(17, (void*)&lab::MockU32<17>::fn);
    vtSelf.set(65, (void*)&M65);
    for (lab::MockVT* v : {&vtListA, &vtListB}) {
        v->set(18, (void*)&MIter<18>);
        v->set(20, (void*)&Mock20);
        v->set(17, (void*)&MIter<17>);
        v->set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    }
    vtG.set(7, (void*)&Mock7);
    vtG.set(41, (void*)&lab::MockU32<41, uint32_t>::fn);
    alignas(16) uint8_t listA[0x40];
    alignas(16) uint8_t listB[0x40];
    alignas(16) uint8_t g58[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_blkA, sizeof g_blkA);
    sc.add(g_blkB, sizeof g_blkB);
    sc.add(listA, sizeof listA);
    sc.add(listB, sizeof listB);
    sc.add(g_allocBlk, sizeof g_allocBlk);
    for (auto& i : g_itm) sc.add(i, sizeof i);
    for (auto& y : g_ys) sc.add(y, sizeof y);
    sys.declare(sc);
    sc.globalPtr(0x006A8C58, g58, sizeof g58);
    lab::g_retPtrs = {listA, listB};
    auto setup = [&](bool creation) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_blkA, sizeof g_blkA);
        lab::fill(c.rng, g_blkB, sizeof g_blkB);
        lab::fill(c.rng, listA, sizeof listA);
        lab::fill(c.rng, listB, sizeof listB);
        lab::fill(c.rng, g58, sizeof g58);
        lab::fill(c.rng, g_allocBlk, sizeof g_allocBlk);
        for (auto& i : g_itm) lab::fill(c.rng, i, sizeof i);
        for (auto& y : g_ys) lab::fill(c.rng, y, sizeof y);
        sys.fill(c.rng);
        lab::putp(g_self, 0, vtSelf.slot);
        lab::putp(g_self, 0x10, g_blkA);
        lab::putp(listA, 0, vtListA.slot);
        lab::putp(listB, 0, vtListB.slot);
        lab::putp(g58, 0, vtG.slot);
        lab::putp(g_blkA, 8, creation ? nullptr : (c.rng.u32() & 1 ? (void*)listA : (void*)listB));
        lab::putp(g_blkB, 8, c.rng.u32() & 1 ? (void*)listA : (void*)listB);
        lab::putp(g_blkA, 0x10, c.rng.below(4) == 0 ? nullptr : (void*)g_ys[c.rng.below(4)]);
        lab::putp(g_blkB, 0x10, c.rng.below(4) == 0 ? nullptr : (void*)g_ys[c.rng.below(4)]);
        // item pool: three items; pool[2] sits inside the system interface block in a third of the cases (alias with sys+0x38)
        g_pool[0] = g_itm[0] + 0x20;
        g_pool[1] = g_itm[1] + 0x20;
        g_pool[2] = (c.rng.below(3) == 0) ? static_cast<uint8_t*>(sys.blk) + 0x20 : g_itm[2] + 0x20;
        for (uint8_t* p : g_pool) {
            if (c.rng.below(3) == 0) lab::put32(p, 0x28, 0); else lab::put32(p, 0x28, c.rng.u32() | 1u);
            if (c.rng.below(3) == 0) lab::put32(p - 4, 0, 0); else lab::put32(p - 4, 0, c.rng.u32() | 1u);
        }
        // pool bookkeeping: function pointer and range around a random pool item
        lab::put32(g58, 8, c.rng.below(4) == 0 ? 0u : (uint32_t)(uintptr_t)&FnMock);
        const uint32_t esi = (uint32_t)(uintptr_t)g_pool[c.rng.below(3)];
        uint32_t lo, hi;
        switch (c.rng.below(7)) {
        case 0: lo = esi - 8; hi = esi + 8; break;
        case 1: lo = esi; hi = esi + 1; break;
        case 2: lo = esi + 1; hi = esi + 16; break;          // lo > esi: out
        case 3: lo = esi - 16; hi = esi; break;               // hi == esi: out
        case 4: lo = esi; hi = esi; break;
        case 5: lo = 0; hi = 0xFFFFFFFFu; break;
        default: lo = c.rng.u32(); hi = c.rng.u32(); break;
        }
        lab::put32(g58, 0x0C, lo);
        lab::put32(g58, 0x10, hi);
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
        lab::Orig(c, [&] { return original(g_self, a1, a2); });
        g_armed = false;
        const std::vector<uint32_t> logO = lab::g_env.log;
        sc.keepOrig();
        lab::g_env.reset(seed);
        void* m = nullptr;
        const bool survived = RunMineCatch(g_self, a1, a2, &m);
        c.eq32(0u, survived ? 1u : 0u, "the reimplementation faults at the null list like the original");
        c.eqLog(logO, lab::g_env.log);
        sc.compare(c, "post-state (null allocation)");
    }
    g_nullAlloc = false;
    for (int i = 0; i < 9000; ++i) {
        setup(c.rng.below(4) == 0);
        uint32_t a1 = c.rng.u32();
        if (c.rng.below(2)) a1 |= 8u; else a1 &= ~8u;
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1, a2); }, [&] { return h2::impl::ZGEOM_vf062(g_self, nullptr, a1, a2); });
    }
    lab::g_retPtrs.clear();
    RemoveVectoredExceptionHandler(veh);
}
