// Differential test: FUN_005e5d60 (0x005E5D60, __thiscall(out, hint, key), RET 0xC, std::map insert with a position hint) against the original code.
// this = {+0 head, +4 count (0 sometimes)}; nodes are 0x20-byte blocks (node 0 = head; head+5 = begin, head+9 = rightmost, both random non-null nodes); the hint is begin()
// (1 in 3), end() = head (1 in 3) or another node; node +9 fields are 0 one time in 3. Mocks (all log what they get; pointers to the callers' own stack slots are logged by the
// value behind them, never by address):
//   0x005E5F20 (ECX = &it, arg = &hint, RET 4): logs *arg and stores it into *ECX (one time in 6 another node, so that a body which used the hint directly would differ);
//   0x005DE070 (less, ECX + EDX, RET, AL): logs ECX, EDX, returns a random EAX (AL 0 one time in 3);
//   0x005DD610 (--it, ECX = &prev, RET): logs *ECX, stores a random node into it;
//   0x005E6400 (RET 4, ECX = this): logs, returns the new-node block;  0x005DD660 (ECX + EDX, RET): logs;
//   0x005E60E0 (RET 0x10, ECX = this): logs all 4 args, returns random;
//   0x005E6280 (RET 8, ECX = this, arg1 = the caller's pair buffer): logs ECX and the key, writes a random node + byte into the buffer (5 bytes, what the real one writes) and
//              returns either that buffer or a separate pair block (random node in it), so the body must read the node through the returned pointer.
// EAX = out (full); out, this, the nodes, the pair block and the new node are compared.
// hint == begin() == 0 (head+5 = 0, one case in 8): the inlined _Insert then stores the new node through node 0 ([0+9] or [0+5]: the original's own page-0 access, and
// the reimplementation's too). A vectored handler logs and skips exactly that one store on both sides: an access violation WRITING address 5 or 9 by a 3-byte
// `mov [reg+disp8],reg` (89 /r, mod 01, no SIB); anything else is not handled (the test then crashes instead of passing).
// LIMIT: the real comparator, allocator, rebalance, iterator decrement and inner insert functions are not run.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e5d60.cpp"

namespace {
uint8_t* k5e5d60_nodes[5];
uint8_t* k5e5d60_newn;
uint8_t* k5e5d60_pairb;
void __fastcall k5e5d60_Copy(uint32_t* ecx, uint32_t, const uint32_t* a) {
    lab::rec(0x005E5F20, nullptr, *a);
    const uint32_t r = lab::ret32();
    *ecx = (r % 6u == 0) ? (uint32_t)(uintptr_t)k5e5d60_nodes[(r >> 8) % 5u] : *a;
}
uint32_t __fastcall k5e5d60_Less(uint32_t ecx, uint32_t edx) {
    lab::rec(0x005DE070, nullptr, ecx, edx);
    const uint32_t r = lab::ret32();
    return (r % 3u == 0) ? (r & 0xFFFFFF00u) : (r | 1u);
}
void __fastcall k5e5d60_Dec(uint32_t* ecx, uint32_t) { lab::rec(0x005DD610, nullptr, *ecx); *ecx = (uint32_t)(uintptr_t)k5e5d60_nodes[lab::ret32() % 5u]; }
uint32_t __fastcall k5e5d60_Make(uint32_t ecx, uint32_t, uint32_t k) { lab::rec(0x005E6400, nullptr, ecx, k); return (uint32_t)(uintptr_t)k5e5d60_newn; }
void __fastcall k5e5d60_Bal(uint32_t ecx, uint32_t edx) { lab::rec(0x005DD660, nullptr, ecx, edx); }
uint32_t __fastcall k5e5d60_Ins(uint32_t ecx, uint32_t, uint32_t a, uint32_t b, uint32_t y, uint32_t k) { lab::rec(0x005E60E0, nullptr, ecx, a, b, y, k); return lab::ret32(); }
uint32_t __fastcall k5e5d60_Uniq(uint32_t ecx, uint32_t, uint8_t* pr, uint32_t k) {
    lab::rec(0x005E6280, nullptr, ecx, k);
    const uint32_t r = lab::ret32();
    const uint32_t node = (uint32_t)(uintptr_t)k5e5d60_nodes[r % 5u];
    std::memcpy(pr, &node, 4);
    pr[4] = (uint8_t)(r >> 8);
    return (r & 0x10000u) ? (uint32_t)(uintptr_t)k5e5d60_pairb : (uint32_t)(uintptr_t)pr;
}
volatile bool k5e5d60_armed = false;
LONG CALLBACK k5e5d60_Veh(EXCEPTION_POINTERS* e) {
    if (!k5e5d60_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    if (e->ExceptionRecord->NumberParameters < 2 || e->ExceptionRecord->ExceptionInformation[0] != 1) return EXCEPTION_CONTINUE_SEARCH;
    const ULONG_PTR at = e->ExceptionRecord->ExceptionInformation[1];
    if (at != 5 && at != 9) return EXCEPTION_CONTINUE_SEARCH;
    const uint8_t* ip = reinterpret_cast<const uint8_t*>(e->ContextRecord->Eip);
    if (ip[0] != 0x89 || (ip[1] >> 6) != 1 || (ip[1] & 7) == 4 || ip[2] != at) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xDEAD0000u + (uint32_t)at, nullptr);
    e->ContextRecord->Eip += 3;
    return EXCEPTION_CONTINUE_EXECUTION;
}
}

LAB_TEST(0x005E5D60, 435, FUN_005e5d60) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*, uint32_t, void*);
    const Fn original = (Fn)0x005E5D60;
    lab::CallMocks cm;
    cm.mock(0x005E5F20, (void*)&k5e5d60_Copy);
    cm.mock(0x005DE070, (void*)&k5e5d60_Less);
    cm.mock(0x005DD610, (void*)&k5e5d60_Dec);
    cm.mock(0x005E6400, (void*)&k5e5d60_Make);
    cm.mock(0x005DD660, (void*)&k5e5d60_Bal);
    cm.mock(0x005E60E0, (void*)&k5e5d60_Ins);
    cm.mock(0x005E6280, (void*)&k5e5d60_Uniq);
    cm.sites({0x005E5D70, 0x005E5D98, 0x005E5DBB, 0x005E5DC7, 0x005E5DE0, 0x005E5E12, 0x005E5E42, 0x005E5E5B, 0x005E5E71, 0x005E5E8E, 0x005E5EA0, 0x005E5EB2,
              0x005E5ED1, 0x005E5EE7, 0x005E5EFE});
    if (!cm.ok()) c.fail("call mocks not set up");
    PVOID veh = AddVectoredExceptionHandler(1, k5e5d60_Veh);
    k5e5d60_armed = true;
    alignas(16) static uint8_t self[0x10], outb[0x10], key[0x10], nodes[5][0x20], newn[0x20], pairb[0x10];
    for (int k = 0; k < 5; ++k) k5e5d60_nodes[k] = nodes[k];
    k5e5d60_newn = newn;
    k5e5d60_pairb = pairb;
    auto A = [](uint8_t* p) { return (uint32_t)(uintptr_t)p; };
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(outb, sizeof outb); sc.add(key, sizeof key); sc.add(newn, sizeof newn); sc.add(pairb, sizeof pairb);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, outb, sizeof outb); lab::fill(c.rng, key, sizeof key); lab::fill(c.rng, newn, sizeof newn);
        lab::fill(c.rng, pairb, sizeof pairb);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        lab::putp(self, 0, nodes[0]);
        if (c.rng.below(5) == 0) lab::put32(self, 4, 0u);
        for (auto& n : nodes) if (c.rng.below(3) == 0) lab::put32(n, 9, 0u);
        lab::put32(nodes[0], 5, c.rng.below(8) == 0 ? 0u : A(nodes[c.rng.below(5)]));
        lab::put32(nodes[0], 9, c.rng.below(8) == 0 ? 0u : A(nodes[c.rng.below(5)]));
        const uint32_t pick = c.rng.below(3);
        uint32_t hint;
        if (pick == 0) std::memcpy(&hint, nodes[0] + 5, 4);
        else if (pick == 1) hint = A(nodes[0]);
        else hint = A(nodes[c.rng.below(5)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, outb, hint, key); },
                  [&] { return h2::impl::FUN_005e5d60(self, nullptr, outb, hint, key); });
    }
    k5e5d60_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
