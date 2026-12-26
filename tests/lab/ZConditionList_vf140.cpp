// Differential test: ZConditionList_vf140 (0x0046C0E0) against the original code.
// Mocks: the list at [0x18] (vf18 writes a 12-byte cookie whose third dword is the number of elements left; vf20 counts it down and logs the cookie bytes), the geometry objects
// returned by GeomRefToPtr 0x00424330 (first child at +8 from a small value set so that d == c happens, vf21 = next child, counted down in the block at +0x10), the allocator
// 0x004DFA10 (cdecl; hands out pool blocks, reset per run), free 0x004029D0 (cdecl), and every vector / string helper (log the BYTES behind stack pointers, write their whole output).
// Stack addresses are logged as a marker + hash of the bytes behind them (the two frames differ).
// Not comparable: a NULL 0x98-byte allocation (the original then writes [0x90]: page 0) -- run on the ORIGINAL alone with a vectored handler that skips that store, for the
// coverage of 0x0046C1FE. Unreachable: 0x0046C132..0x0046C13F (see the reimplementation's header).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZConditionList_vf140.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
void logObj(const void* p, size_t n) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(h);
}
void fillObj(void* p, size_t n) { for (size_t k = 0; k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32()); }

alignas(16) uint8_t g_self[0x40];
alignas(16) uint8_t g_vec[0x10];
alignas(16) uint8_t g_data[0x100];
alignas(16) uint8_t g_list[0x20];
alignas(16) uint8_t g_geom[3][0x20];
alignas(16) uint8_t g_pool[24][0x200];
lab::SysIf g_sys;
int g_alloc = 0;
bool g_nullAlloc = false, g_armed = false;
const uint32_t kChild[3] = {0x11110000u, 0x22220000u, 0x33330000u};

uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    if (n == 0x98 && g_nullAlloc) return 0;
    void* p = g_pool[g_alloc < 24 ? g_alloc : 23];
    ++g_alloc;
    return lab::u32Of(p);
}
uint32_t __cdecl M4029D0(uint32_t p) { lab::rec(0x004029D0, nullptr, p); return lab::ret32(); }
uint32_t __fastcall M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    return lab::u32Of(g_geom[lab::ret32() % 3]);
}
uint32_t __fastcall M5BDB40(void* self, void*, uint32_t f) {
    lab::rec(0x005BDB40, self, f);
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | ((r & 3) == 0 ? 1u : 0u);
}
uint32_t __fastcall M5BD700(void* self, void*, void* v) {
    lab::rec(0x005BD700, self);
    logObj(v, 12);
    fillObj(v, 12);
    return lab::ret32();
}
uint32_t __fastcall M5BD5D0(void* self, void*, void* v) {
    lab::rec(0x005BD5D0, self);
    logObj(v, 12);
    fillObj(v, 12);
    return lab::ret32();
}
uint32_t __fastcall M5BD0E0(void* self, void*, void* m, void* v) {
    lab::rec(0x005BD0E0, self);
    logObj(m, 0);
    logObj(v, 12);
    fillObj(m, 36);
    fillObj(v, 12);
    return lab::ret32();
}
uint32_t __fastcall M5BDE90(void* self, void*, void* s, uint32_t k) {
    lab::rec(0x005BDE90, self, k);
    logObj(s, 0);
    fillObj(s, 0x80);
    return (lab::ret32() & 3) ? lab::u32Of(s) : lab::ret32();
}
uint32_t __fastcall M5B3060(void* self, void*) {
    lab::rec(0x005B3060, nullptr);
    logObj(self, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(self, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B22E0(uint32_t hay, const void* needle) {
    lab::rec(0x005B22E0, nullptr, hay, needle);
    return (lab::ret32() & 3) == 0 ? lab::ret32() | 1u : 0u;
}
uint32_t __fastcall M18(void* self, void*, void* it) {
    lab::rec(18, self);
    logObj(it, 0);
    const uint32_t r = lab::ret32() % 6;
    lab::put32(it, 0, lab::ret32());
    lab::put32(it, 4, lab::ret32());
    lab::put32(it, 8, r < 2 ? 0u : r < 5 ? 1u : 2u);
    return lab::ret32();
}
uint32_t __fastcall M20(void* self, void*, void* it) {
    lab::rec(20, self);
    logObj(it, 12);
    const uint32_t left = lab::get32(it, 8);
    if (left > 0) {
        lab::put32(it, 8, left - 1);
        lab::put32(it, 0, lab::ret32() | 1u);
    } else {
        lab::put32(it, 0, 0u);
    }
    lab::put32(it, 4, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M21(void* self, void*, uint32_t* pc) {     // geometry: next child
    lab::rec(21, self, *pc);
    const uint32_t left = lab::get32(self, 0x10);
    if (left > 0) {
        lab::put32(self, 0x10, left - 1);
        *pc = kChild[lab::ret32() % 3];
    } else {
        *pc = 0;
    }
    return lab::ret32();
}
LONG CALLBACK NullVeh(EXCEPTION_POINTERS* e) {                 // `mov [ebp+0x90],eax` with EBP = 0 at 0x0046C270 (original alone)
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    if (e->ContextRecord->Eip == 0x0046C270) {
        e->ContextRecord->Eip += 6;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

LAB_TEST(0x0046C0E0, 994, ZConditionList_vf140) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046C0E0;
    PVOID veh = AddVectoredExceptionHandler(1, NullVeh);
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005BDB40, (void*)&M5BDB40);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);
    cm.mock(0x005BD700, (void*)&M5BD700);
    cm.mock(0x005BD0E0, (void*)&M5BD0E0);
    cm.mock(0x005BDED0, (void*)&lab::MockU32<0x005BDED0>::fn);
    cm.mock(0x005B22E0, (void*)&M5B22E0);
    cm.mock(0x005BD5D0, (void*)&M5BD5D0);
    cm.mock(0x005BDE90, (void*)&M5BDE90);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x0046C145, 0x0046C194, 0x0046C1B3, 0x0046C1C5, 0x0046C218, 0x0046C241, 0x0046C26B, 0x0046C297, 0x0046C2AA, 0x0046C2ED, 0x0046C303,
              0x0046C30F, 0x0046C325, 0x0046C35D, 0x0046C36B, 0x0046C391, 0x0046C3E2, 0x0046C3F2, 0x0046C405, 0x0046C414, 0x0046C427, 0x0046C43E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT lvt, gvt;
    lvt.set(18, (void*)&M18);
    lvt.set(20, (void*)&M20);
    gvt.set(21, (void*)&M21);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_vec, sizeof g_vec);
    sc.add(g_data, sizeof g_data);
    sc.add(g_list, sizeof g_list);
    for (auto& b : g_geom) sc.add(b, sizeof b);
    sc.add(g_pool, sizeof g_pool);
    g_sys.declare(sc);
    sc.global(0x006A8C88, 4);                                   // read only by the unreachable assert branch
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_vec, sizeof g_vec);
        lab::fill(c.rng, g_data, sizeof g_data);
        lab::fill(c.rng, g_list, sizeof g_list);
        for (auto& b : g_geom) lab::fill(c.rng, b, sizeof b);
        memset(g_pool, 0, sizeof g_pool);
        for (int k = 0; k < 24; ++k) lab::put32(g_pool[k], 4 * c.rng.below(0x80), c.rng.u32());
        g_sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        const uint32_t x = c.rng.u32();
        lab::put32(g_self, 0x20, (x & 7) == 0 ? c.rng.u32() : (x & 7) == 1 ? 0u : 1u);
        lab::putp(g_self, 0x28, g_vec);
        lab::putp(g_vec, 0, g_data);
        const uint32_t cap = c.rng.below(5);
        lab::put32(g_vec, 4, cap);
        lab::put32(g_vec, 8, c.rng.below(cap + 1));
        if (((x >> 3) & 7) == 0) lab::put32(g_self, 0x18, 0); else lab::putp(g_self, 0x18, g_list);
        lab::putp(g_list, 0, lvt.slot);
        for (auto& b : g_geom) {
            lab::putp(b, 0, gvt.slot);
            const uint32_t y = c.rng.u32();
            lab::put32(b, 8, (y & 3) == 0 ? 0u : kChild[(y >> 2) % 3]);
            lab::put32(b, 0x10, (y >> 4) % 3);
        }
        const uint32_t seed = c.rng.u32();
        if (i % 97 == 13) {                                     // NULL record allocation: original alone (it writes [0x90])
            lab::put32(g_self, 0x20, 1);
            lab::putp(g_self, 0x18, g_list);
            sc.save();
            lab::g_env.reset(seed);
            g_alloc = 0;
            g_nullAlloc = true;
            g_armed = true;
            lab::Orig(c, [&] { return original(g_self); });
            g_armed = false;
            g_nullAlloc = false;
            sc.restore();
            ++c.cases;
            continue;
        }
        lab::Both(c, sc, seed, [&] { g_alloc = 0; return original(g_self); }, [&] { g_alloc = 0; return h2::impl::ZConditionList_vf140(g_self, nullptr); });
    }
    RemoveVectoredExceptionHandler(veh);
}
