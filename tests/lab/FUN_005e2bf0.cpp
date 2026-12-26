// Differential test: FUN_005e2bf0 (0x005E2BF0, __thiscall, RET 12: out, hint, v) against the original code.
// Tree fixture: this (8 bytes: head pointer, size 0 / random), head node H, six pool nodes N0..N5 (0x20 bytes each: parent / left / right pointers; children
// only point at higher-numbered nodes so the root walk always ends), head+1 = N0 (or null: empty tree), head+5 = leftmost (a random node, or H),
// head+9 = rightmost (a random node, or H). hint = the leftmost, the head, or a random node. The value v is its own block. Mocks (all log their non-stack
// arguments; stack temporaries are logged by contents):
//   less 0x005DE070 __fastcall(a, b) -> AL random, upper EAX bits junk;  new node 0x005E31E0 thiscall RET 4 -> one of two fresh node blocks;
//   begin 0x005E3200 thiscall RET 4 writes *arg (the real leftmost or a random node) and returns arg;  _Insert 0x005E2EC0 thiscall RET 16 writes a node into
//   *ret and returns ret or another iterator block (the EAX is what the caller must hand on);  pair 0x005E3210 thiscall RET 8 copies *it and the flag byte
//   like the real one;  --it 0x005DD610 thiscall (plain RET) logs and replaces *it with a pool node;  rebalance 0x005DD660 __fastcall(node, &root);
//   insert 0x005E3060 thiscall RET 8 writes a scripted pair and returns it or another pair block.
// EAX (= out) compared in full; out, the tree and every node compared after the call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e2bf0.cpp"

namespace {
alignas(16) uint8_t k2BF0_T[0x10], k2BF0_H[0x20], k2BF0_N[6][0x20], k2BF0_New[2][0x20], k2BF0_V[0x10], k2BF0_O[0x10], k2BF0_IB[0x10], k2BF0_PB[0x10];
uint32_t k2BF0_G(const void* p, size_t off) { uint32_t v; memcpy(&v, static_cast<const uint8_t*>(p) + off, 4); return v; }
void* k2BF0_Node() { return k2BF0_N[lab::ret32() % 6]; }
uint32_t __fastcall k2BF0_Less(const void* a, const void* b) {
    lab::rec(0x005DE070u, a, b);
    return (lab::ret32() & 0xFFFFFF00u) | (lab::ret32() & 1u);
}
void* __fastcall k2BF0_NewNode(void* self, void*, const void* v) {
    lab::rec(0x005E31E0u, self, v);
    return k2BF0_New[lab::ret32() & 1];
}
void* __fastcall k2BF0_Begin(void* self, void*, void* out) {
    lab::rec(0x005E3200u, self);
    const uint32_t r = lab::ret32() % 3;
    lab::put32(out, 0, r != 0 ? k2BF0_G(reinterpret_cast<void*>((uintptr_t)k2BF0_G(self, 0)), 5) : (uint32_t)(uintptr_t)k2BF0_Node());
    return out;
}
void* __fastcall k2BF0_Insert(void* self, void*, void* ret, const void* x, const void* y, const void* v) {
    lab::rec(0x005E2EC0u, self, x, y, v, ret == k2BF0_O ? 1u : 0u);
    lab::putp(ret, 0, k2BF0_Node());
    if (lab::ret32() & 1) return ret;
    lab::putp(k2BF0_IB, 0, k2BF0_Node());
    return k2BF0_IB;
}
void* __fastcall k2BF0_Pair(void* pair, void*, const void* it, const void* flag) {
    lab::rec(0x005E3210u, nullptr, k2BF0_G(it, 0), *static_cast<const uint8_t*>(flag));
    lab::put32(pair, 0, k2BF0_G(it, 0));
    static_cast<uint8_t*>(pair)[4] = *static_cast<const uint8_t*>(flag);
    return pair;
}
uint32_t __fastcall k2BF0_Dec(void* it, void*) {
    lab::rec(0x005DD610u, nullptr, k2BF0_G(it, 0));
    lab::putp(it, 0, k2BF0_Node());
    return lab::ret32();
}
uint32_t __fastcall k2BF0_Fix(void* node, void* root) { lab::rec(0x005DD660u, node, root); return lab::ret32(); }
void* __fastcall k2BF0_Ins(void* self, void*, void* pair, const void* v) {
    lab::rec(0x005E3060u, self, v);
    lab::putp(pair, 0, k2BF0_Node());
    static_cast<uint8_t*>(pair)[4] = (uint8_t)lab::ret32();
    if (lab::ret32() & 1) return pair;
    lab::putp(k2BF0_PB, 0, k2BF0_Node());
    return k2BF0_PB;
}
volatile bool k2BF0_Armed = false;
uint32_t k2BF0_Next = 0;
// Resume stub: one jump to the instruction after the skipped store, so the trap flag's first single-step lands ON that instruction (it is recorded).
__declspec(naked) void k2BF0_Resume() { __asm { jmp dword ptr [k2BF0_Next] } }
// Original-only cases with a null hint (= a null leftmost): the original stores through the null hint at 0x005E2C41 (mov [9],edi, 6 bytes) or 0x005E2C65
// (mov [ebp+5],edi, 3 bytes); the handler skips exactly those two stores (and keeps the trap flag set so the tracer goes on recording) so the rest of that path runs (coverage only, nothing compared).
LONG CALLBACK k2BF0_Veh(EXCEPTION_POINTERS* e) {
    if (!k2BF0_Armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT* x = e->ContextRecord;
    if (x->Eip == 0x005E2C41u) { lab::rec(0xA0A0A0A0u, nullptr); k2BF0_Next = x->Eip + 6; x->Eip = (DWORD)(uintptr_t)&k2BF0_Resume; x->EFlags |= 0x100; return EXCEPTION_CONTINUE_EXECUTION; }
    if (x->Eip == 0x005E2C65u) { lab::rec(0xA1A1A1A1u, nullptr); k2BF0_Next = x->Eip + 3; x->Eip = (DWORD)(uintptr_t)&k2BF0_Resume; x->EFlags |= 0x100; return EXCEPTION_CONTINUE_EXECUTION; }
    return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

LAB_TEST(0x005E2BF0, 718, FUN_005e2bf0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*, const void*);
    const Fn original = (Fn)(uintptr_t)0x005E2BF0;
    lab::CallMocks cm;
    cm.mock(0x005DE070, (void*)&k2BF0_Less);
    cm.mock(0x005E31E0, (void*)&k2BF0_NewNode);
    cm.mock(0x005E3200, (void*)&k2BF0_Begin);
    cm.mock(0x005E2EC0, (void*)&k2BF0_Insert);
    cm.mock(0x005E3210, (void*)&k2BF0_Pair);
    cm.mock(0x005DD610, (void*)&k2BF0_Dec);
    cm.mock(0x005DD660, (void*)&k2BF0_Fix);
    cm.mock(0x005E3060, (void*)&k2BF0_Ins);
    cm.sites({0x005E2C18, 0x005E2C2E, 0x005E2C3A, 0x005E2C5E, 0x005E2CA7, 0x005E2CCF, 0x005E2CF0, 0x005E2CFA, 0x005E2D17, 0x005E2D25, 0x005E2D46,
              0x005E2D50, 0x005E2D7C, 0x005E2DA9, 0x005E2DC4, 0x005E2DD0, 0x005E2DE9, 0x005E2E1B, 0x005E2E3B, 0x005E2E4D, 0x005E2E5B, 0x005E2E7A,
              0x005E2E8E, 0x005E2EA7});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(k2BF0_T, sizeof k2BF0_T);
    sc.add(k2BF0_H, sizeof k2BF0_H);
    sc.add(k2BF0_N, sizeof k2BF0_N);
    sc.add(k2BF0_New, sizeof k2BF0_New);
    sc.add(k2BF0_V, sizeof k2BF0_V);
    sc.add(k2BF0_O, sizeof k2BF0_O);
    sc.add(k2BF0_IB, sizeof k2BF0_IB);
    sc.add(k2BF0_PB, sizeof k2BF0_PB);
    {   // the null-hint path: original only (its own page-0 stores), 40 cases
        PVOID veh = AddVectoredExceptionHandler(1, k2BF0_Veh);
        k2BF0_Armed = true;
        for (int i = 0; i < 40; ++i) {
            lab::fill(c.rng, k2BF0_H, sizeof k2BF0_H);
            lab::fill(c.rng, k2BF0_New, sizeof k2BF0_New);
            lab::putp(k2BF0_H, 1, nullptr);
            lab::putp(k2BF0_H, 5, nullptr);
            lab::putp(k2BF0_H, 9, c.rng.coin() ? nullptr : (void*)k2BF0_N[0]);
            lab::putp(k2BF0_T, 0, k2BF0_H);
            lab::put32(k2BF0_T, 4, 1u + c.rng.below(100));
            lab::g_env.reset(c.rng.u32());
            lab::Orig(c, [&] { return original(k2BF0_T, k2BF0_O, nullptr, k2BF0_V); });
        }
        k2BF0_Armed = false;
        RemoveVectoredExceptionHandler(veh);
    }
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, k2BF0_T, sizeof k2BF0_T);
        lab::fill(c.rng, k2BF0_H, sizeof k2BF0_H);
        lab::fill(c.rng, k2BF0_N, sizeof k2BF0_N);
        lab::fill(c.rng, k2BF0_New, sizeof k2BF0_New);
        lab::fill(c.rng, k2BF0_V, sizeof k2BF0_V);
        lab::fill(c.rng, k2BF0_O, sizeof k2BF0_O);
        lab::fill(c.rng, k2BF0_IB, sizeof k2BF0_IB);
        lab::fill(c.rng, k2BF0_PB, sizeof k2BF0_PB);
        for (int k = 0; k < 6; ++k) {
            lab::putp(k2BF0_N[k], 1, c.rng.coin() ? (void*)k2BF0_H : (void*)k2BF0_N[c.rng.below(6)]);
            lab::putp(k2BF0_N[k], 5, (k < 5 && c.rng.coin()) ? (void*)k2BF0_N[k + 1 + c.rng.below(5 - k)] : nullptr);
            lab::putp(k2BF0_N[k], 9, (k < 5 && c.rng.coin()) ? (void*)k2BF0_N[k + 1 + c.rng.below(5 - k)] : nullptr);
        }
        lab::putp(k2BF0_H, 1, c.rng.below(6) == 0 ? nullptr : (void*)k2BF0_N[0]);
        lab::putp(k2BF0_H, 5, c.rng.below(6) == 0 ? (void*)k2BF0_H : (void*)k2BF0_N[c.rng.below(6)]);
        lab::putp(k2BF0_H, 9, c.rng.below(6) == 0 ? (void*)k2BF0_H : (void*)k2BF0_N[c.rng.below(6)]);
        lab::putp(k2BF0_T, 0, k2BF0_H);
        lab::put32(k2BF0_T, 4, c.rng.below(4) == 0 ? 0u : 1u + c.rng.below(100));
        const uint32_t hm = c.rng.below(3);
        uint8_t* hint = hm == 0 ? reinterpret_cast<uint8_t*>((uintptr_t)k2BF0_G(k2BF0_H, 5)) : hm == 1 ? k2BF0_H : k2BF0_N[c.rng.below(6)];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(k2BF0_T, k2BF0_O, hint, k2BF0_V); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005e2bf0(k2BF0_T, nullptr, reinterpret_cast<uint32_t*>(k2BF0_O), hint, k2BF0_V); });
    }
}
