// Differential test: ZSHOTOBJ_ctor (0x004862D0) against the original code. Global fixtures: 0x006A8C64 (g_pSysInterface, pointer; lab::SysIf) and 0x006ABD1C (instance counter,
// read-modify-write). The direct callees are mocked (tests/lab/callmock.h):
//   0x00455100  ZSTDOBJ base constructor __thiscall(this, a1, a2, a3): scribbles over [0, 0x18) (the vtable store must come AFTER it)
//   0x004206E0  RegisterZMsg __thiscall(engine, name, 0, file, line): returns a full random EAX (the original stores only AX as a WORD); logs the ZMsg words stored so far (so each store must
//               come BEFORE the next call) and then changes what the global points at: after call 0 the engine pointer at [sys+0x98], after call 1 the global itself (a second system block),
//               after call 2 the engine pointer of that block, so every call must RE-READ g_pSysInterface and [g+0x98] like the original
//   0x004DFA10  allocator (cdecl, one stack arg popped by the caller): non-zero value, or 0 on the null iterations
//   0x005C5CC0  helper-object constructor __thiscall(p), RET: returns a pointer to one of two test blocks (the original writes byte[obj+0x6C] = 1 through the RESULT, not through p)
// The allocation-failure path (obj == 0): the original stores 1 to address 0x6C (the NULL page cannot be mapped on Windows 10+): it is traced on the ORIGINAL alone, a vectored handler
// skips the faulting store (0x004863C4); the reimplementation does the same store through the null pointer (same access violation) and is not run on those iterations.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSHOTOBJ_ctor.cpp"

namespace {
alignas(16) uint8_t g_self[0x80];
alignas(16) uint8_t g_objA[0x80];
alignas(16) uint8_t g_objB[0x80];
alignas(16) uint8_t g_blk2[0x200];             // a second "system interface" (only +0x98 is read)
alignas(16) uint8_t g_eng2[0x10], g_eng3[0x10], g_eng4[0x10];
int g_calls = 0;
bool g_nullAlloc = false;
volatile bool g_armed = false;
lab::SysIf* g_sys = nullptr;

void touchEngines() {                          // what call number g_calls does to the pointers the original re-reads
    switch (g_calls) {
        case 0: lab::putp(g_sys->blk, 0x98, g_eng2); break;
        case 1: lab::put32((void*)0x006A8C64, 0, (uint32_t)(uintptr_t)g_blk2); lab::putp(g_blk2, 0x98, g_eng3); break;
        case 2: lab::putp(g_blk2, 0x98, g_eng4); break;
        default: break;
    }
}
uint32_t __fastcall M455100(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00455100, self, a1, a2, a3);
    for (uint32_t off = 0; off < 0x18; off += 4) lab::put32(g_self, off, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M4206E0(void* self, void*, uint32_t name, uint32_t zero, uint32_t file, uint32_t line) {
    lab::rec(0x004206E0, self, name, zero, file, line);
    lab::g_env.log.push_back(lab::get32(g_self, 0));
    lab::g_env.log.push_back(lab::get32(g_self, 0x55));
    lab::g_env.log.push_back(lab::get32(g_self, 0x57));
    lab::g_env.log.push_back(lab::get32(g_self, 0x59));
    lab::g_env.log.push_back(lab::get32(g_self, 0x5B));
    touchEngines();
    ++g_calls;
    return lab::ret32();
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return g_nullAlloc ? 0u : (r | 0x00010000u);
}
void* __fastcall M5C5CC0(void* self, void*) {
    lab::rec(0x005C5CC0, self);
    return (lab::ret32() & 1) ? (void*)g_objA : (void*)g_objB;
}

LONG CALLBACK NullAllocVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT* cx = e->ContextRecord;
    if (cx->Eip == 0x004863C4) { cx->Eip = 0x004863C8; return EXCEPTION_CONTINUE_EXECUTION; }     // mov byte ptr [eax+0x6c],1 with eax = 0
    return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

LAB_TEST(0x004862D0, 270, ZSHOTOBJ_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004862D0;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&M455100);
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005C5CC0, (void*)&M5C5CC0);
    cm.sites({0x004862FE, 0x0048632A, 0x0048634D, 0x00486370, 0x00486392, 0x0048639D, 0x004863B4});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, NullAllocVeh);
    lab::SysIf sys;
    g_sys = &sys;
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_objA, sizeof g_objA);
    sc.add(g_objB, sizeof g_objB);
    sc.add(g_blk2, sizeof g_blk2);
    sys.declare(sc);
    sc.global(0x006ABD1C, 4);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_objA, sizeof g_objA);
        lab::fill(c.rng, g_objB, sizeof g_objB);
        lab::fill(c.rng, g_blk2, sizeof g_blk2);
        sys.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);
        sc.randomizeGlobals(c.rng);
        switch (c.rng.below(4)) {
            case 0: sc.setG<uint32_t>(0x006ABD1C, 0xFFFFFFFFu); break;       // wraps to 0
            case 1: sc.setG<uint32_t>(0x006ABD1C, 0u); break;
            default: break;
        }
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        const uint32_t seed = c.rng.u32();
        if (i % 40 == 5) {                                                   // allocation failure: original alone
            g_nullAlloc = true;
            g_calls = 0;
            sc.save();
            lab::g_env.reset(seed);
            g_armed = true;
            lab::Orig(c, [&] { return original(g_self, a1, a2, a3); });
            g_armed = false;
            sc.restore();
            g_nullAlloc = false;
            ++c.cases;
            continue;
        }
        lab::Both(c, sc, seed, [&] { g_calls = 0; return original(g_self, a1, a2, a3); },
                  [&] { g_calls = 0; return h2::impl::ZSHOTOBJ_ctor(g_self, nullptr, a1, a2, a3); });
    }
    RemoveVectoredExceptionHandler(veh);
}
