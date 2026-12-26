// Differential test: ZConditionList_vf110 (0x0046E5A0) against the original code. Lab v2; every callee is mocked:
//   direct: 0x004DFA10 (cdecl allocator: the 0x1C-byte list object, then the 16-byte record block (cnt<<4) and the pointer array (cnt<<2); it sometimes changes [this+0x56] behind the function's back
//   (the second size is computed from the re-read field), 0x005ADE50 (list ctor, returns the test list), 0x00445090 (base load; it sometimes swaps [this+0x18] to a second list), 0x005BF8E0
//   (record type byte, AL scripted: 3 then 7 for the full path), 0x005C0460 (int reader: writes L4 through the pointer), 0x005C07E0 (blob reader: writes the blob pointer through &L0, returns a
//   count: 0 / positive / negative), 0x0046D5D0 (blob consumer: logs the six view words), 0x005DE610 (view dtor), 0x005BF900 (NAKED pass-through: like the real routine it sometimes returns
//   (entry EAX & 0xFFFFFF00) | 0xFF without writing EAX, so the full EAX only matches when the reimplementation preloads the same entry EAX on every path: 0 / the 2nd allocation / the last slot-20 item);
//   virtual (the list object): slots 5 (entry count: 0, 1..4, negative), 18 (begin, &J or &K), 20 (next, &K: item handle, K[0] set for a scripted number of rounds), 21 (next, &J: entry block).
// The mocks learn the frame base from the first pointer into the 0x38-byte frame (L4 = +4, J = +0x14, K = +8) and log frame pointers as OFFSETS, never as stack addresses (R2). Iterators and
// views are written whole (12 / 24 bytes). `rep stosd` (9 dwords behind each slot-21 entry) and the record arrays are compared byte by byte in the post-state.
// Not drivable in the comparison: the creation path with a NULL allocation (the original then loads the vtable of a null list): the original alone, a vectored handler supplies the vtable load.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZConditionList_vf110.cpp"

namespace {
uint8_t* g_base = nullptr;
uint8_t* g_self = nullptr;
int g_nJ = 0, g_nK = 0, g_t = 0, g_na = 0;
bool g_nullNew = false;
volatile bool g_armed = false;
alignas(16) uint8_t g_new[0x40], g_blob[0x40], g_rec[0x140], g_ptrs[0x60], g_items[4][0x40], g_listA[0x20], g_listB[0x20], g_stream[0x40];

void reset() { g_base = nullptr; g_t = 0; g_na = 0; g_nJ = (int)(lab::ret32() % 4); g_nK = (int)(lab::ret32() % 4); }
void first() { if (lab::g_env.log.empty()) reset(); }
void learn(const void* p, uint32_t expected) { if (!g_base) g_base = const_cast<uint8_t*>(static_cast<const uint8_t*>(p)) - expected; }
uint32_t off(const void* p) {
    const uint8_t* b = static_cast<const uint8_t*>(p);
    if (g_base && b >= g_base && b < g_base + 0x38) return 0xF0000000u | (uint32_t)(b - g_base);
    return (uint32_t)(uintptr_t)p;
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    first();
    lab::rec(0x004DFA10u, nullptr, n);
    const uint32_t r = lab::ret32();
    if (n == 0x1Cu) return g_nullNew ? 0u : (uint32_t)(uintptr_t)g_new;
    const int k = g_na++;
    if (k == 0) {
        if ((r & 7) == 0) lab::put32(g_self, 0x56, (r >> 8) % 5u);              // [this+0x56] changes: the second size uses the re-read value
        return ((r & 7) == 1 && g_nK == 0) ? 0u : (uint32_t)(uintptr_t)g_rec;       // a NULL block is only driven when no slot-20 entry will be stored (the original would store through NULL)
    }
    return (uint32_t)(uintptr_t)g_ptrs;
}
uint32_t __fastcall M5ADE50(void* ecx, void*, uint32_t a, uint32_t b) {
    first();
    lab::rec(0x005ADE50u, ecx, a, b);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? (uint32_t)(uintptr_t)g_listB : (uint32_t)(uintptr_t)g_listA;
}
uint32_t __fastcall M445090(void* self, void*, uint32_t st) {
    first();
    lab::rec(0x00445090u, self, st);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::putp(g_self, 0x18, g_listB);                          // the list pointer changes: every later use re-reads it
    return lab::ret32();
}
uint32_t __fastcall M5BF8E0(void* ecx, void*) {
    first();
    lab::rec(0x005BF8E0u, ecx);
    const uint32_t r = lab::ret32();
    const int idx = g_t++;
    uint32_t t = (r & 0xFF);
    if (idx == 0) t = ((r >> 8) % 5 < 3) ? 3u : (t == 3u ? 4u : t);
    else if (idx == 1) t = ((r >> 8) % 5 < 3) ? 7u : (t == 7u ? 5u : t);
    return (lab::ret32() & 0xFFFFFF00u) | (t & 0xFFu);
}
uint32_t __fastcall M5C0460(void* ecx, void*, void* pv, uint32_t n) {
    first();
    learn(pv, 4);
    lab::rec(0x005C0460u, ecx, off(pv), n);
    lab::put32(pv, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C07E0(void* ecx, void*, void* pv) {
    first();
    learn(pv, 0);
    lab::rec(0x005C07E0u, ecx, off(pv));
    lab::putp(pv, 0, g_blob + 4);
    const uint32_t r = lab::ret32();
    switch (r % 6) { case 0: return 0u; case 1: return 1u; case 2: return 2u; case 3: return 100u; case 4: return 0xFFFFFFFFu; default: return 0x80000000u; }
}
uint32_t __fastcall M46D5D0(void* self, void*, void* po) {
    first();
    learn(po, 0x20);
    lab::rec(0x0046D5D0u, self, off(po), lab::get32(po, 0), lab::get32(po, 4), lab::get32(po, 8), lab::get32(po, 12), lab::get32(po, 16), static_cast<const uint8_t*>(po)[0x14]);
    for (int k = 0; k < 6; ++k) lab::put32(po, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5DE610(void* ecx, void*) {
    first();
    lab::rec(0x005DE610u, nullptr, off(ecx));
    return lab::ret32();
}
uint32_t __fastcall M5(void* self, void*) {
    first();
    lab::rec(5u, self);
    const uint32_t r = lab::ret32();
    switch (r % 7) { case 0: return 0u; case 1: return 1u; case 2: return 2u; case 3: return 4u; case 4: return 3u; case 5: return 0xFFFFFFFFu; default: return 2u; }
}
uint32_t __fastcall M18(void* self, void*, void* pi) {
    first();
    learn(pi, 0x14);
    lab::rec(18u, self, off(pi));
    for (int k = 0; k < 3; ++k) lab::put32(pi, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M21(void* self, void*, void* pi) {
    first();
    lab::rec(21u, self, off(pi));
    for (int k = 0; k < 3; ++k) lab::put32(pi, 4 * k, lab::ret32());
    const uint32_t r = lab::ret32();
    if (g_nJ <= 0) return 0u;
    --g_nJ;
    return (uint32_t)(uintptr_t)g_items[r % 4];
}
uint32_t __fastcall M20(void* self, void*, void* pk) {
    first();
    lab::rec(20u, self, off(pk));
    lab::put32(pk, 0, g_nK > 0 ? (lab::ret32() | 1u) : 0u);
    if (g_nK > 0) --g_nK;
    lab::put32(pk, 4, lab::ret32());
    lab::put32(pk, 8, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    first();
    lab::rec(0x005BF900u, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;
    return lab::ret32();
}
__declspec(naked) void M5BF900() { __asm push eax __asm push ecx __asm call H5BF900 __asm add esp, 8 __asm ret }
lab::MockVT* g_vt = nullptr;
LONG CALLBACK NullVeh(EXCEPTION_POINTERS* e) {                                   // `mov edx,[ecx]` with ECX = 0 at 0x0046E6E4 (original alone)
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    if (e->ContextRecord->Eip == 0x0046E6E4) {
        e->ContextRecord->Edx = (DWORD)(uintptr_t)g_vt->slot;
        e->ContextRecord->Eip += 2;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

LAB_TEST(0x0046E5A0, 545, ZConditionList_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                                      // RET 4
    const Fn original = (Fn)0x0046E5A0;
    PVOID veh = AddVectoredExceptionHandler(1, NullVeh);
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005ADE50, (void*)&M5ADE50);
    cm.mock(0x00445090, (void*)&M445090);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005C07E0, (void*)&M5C07E0);
    cm.mock(0x0046D5D0, (void*)&M46D5D0);
    cm.mock(0x005DE610, (void*)&M5DE610);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x0046E5CC, 0x0046E5E6, 0x0046E5FD, 0x0046E604, 0x0046E61A, 0x0046E628, 0x0046E638, 0x0046E68C, 0x0046E699, 0x0046E6FA, 0x0046E727, 0x0046E7A7});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT listVt;
    listVt.set(5, (void*)&M5);
    listVt.set(18, (void*)&M18);
    listVt.set(20, (void*)&M20);
    listVt.set(21, (void*)&M21);
    g_vt = &listVt;
    alignas(16) static uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_new, sizeof g_new);
    sc.add(g_blob, sizeof g_blob);
    sc.add(g_rec, sizeof g_rec);
    sc.add(g_ptrs, sizeof g_ptrs);
    for (auto& it : g_items) sc.add(it, sizeof it);
    sc.add(g_listA, sizeof g_listA);
    sc.add(g_listB, sizeof g_listB);
    sc.add(g_stream, sizeof g_stream);
    g_self = self;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_new, sizeof g_new);
        lab::fill(c.rng, g_blob, sizeof g_blob);
        lab::fill(c.rng, g_rec, sizeof g_rec);
        lab::fill(c.rng, g_ptrs, sizeof g_ptrs);
        for (auto& it : g_items) lab::fill(c.rng, it, sizeof it);
        lab::fill(c.rng, g_listA, sizeof g_listA);
        lab::fill(c.rng, g_listB, sizeof g_listB);
        lab::fill(c.rng, g_stream, sizeof g_stream);
        lab::putp(g_listA, 0, listVt.slot);
        lab::putp(g_listB, 0, listVt.slot);
        lab::put32(g_blob, 0, c.rng.below(0x20));                                     // blob length prefix
        const bool create = c.rng.below(3) == 0;
        lab::putp(self, 0x18, create ? nullptr : (c.rng.coin() ? (void*)g_listA : (void*)g_listB));
        g_nullNew = false;
        const uint32_t seed = c.rng.u32();
        if (create && i % 61 == 7) {                                                  // NULL list allocation: original alone
            g_nullNew = true;
            sc.save();
            lab::g_env.reset(seed);
            g_armed = true;
            lab::Orig(c, [&] { return original(self, g_stream); });
            g_armed = false;
            sc.restore();
            g_nullNew = false;
            ++c.cases;
            continue;
        }
        lab::Both(c, sc, seed, [&] { return original(self, g_stream); }, [&] { return h2::impl::ZConditionList_vf110(self, nullptr, g_stream); });
    }
    RemoveVectoredExceptionHandler(veh);
}
