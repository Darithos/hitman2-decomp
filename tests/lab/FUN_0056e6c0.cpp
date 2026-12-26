// Differential test: FUN_0056e6c0 (0x0056E6C0) against the original code. __stdcall(p), RET 4, ECX / EDX not read (random in both runs).
// Written by hand from the model tests/lab/FUN_0056e330.cpp (sibling: field DWORD +0x113A; call site 0x0056E765); every mock is this file's own.
//   0x00424330  __thiscall(ECX = [[0x006A8C64]+0x98], id), RET 4 (a thunk to 0x00428470, which writes EAX on every path; read from its bytes): mocked at site
//               0x0056E765; logs ECX and id, returns the object block or null (1 in 6)
//   vf115       slot 115 (+0x1CC) of that object, one stack argument (0x2003E8): naked mock, logs ECX and the argument, returns its entry EAX (the object
//               pointer, AL = 0) a quarter of the time, else a random dword with AL = 0 or non-zero; pops 4 (frame evidence in the source header)
//   [0x006A8C88] the null-handler hook: a naked mock (no argument, plain RET) that logs its entry EAX (= its own address) and returns it a third of the time,
//               else a random dword; always set (the INT3 paths of a null hook are not driven: cov_waiver, rule (aa))
// Parameter fixture: p = { value dword, in-list*, out-list* }; a list = { holder*, first, count }, holder -> records (8 bytes: value, type byte).
// The in-list sits in a 256-aligned arena at low address byte 0x01 or a random byte >= 0x20 (the hook path uses p itself as the record, its type byte =
// the low byte of the in-list pointer); a second valid list sits at low byte 0x01, because the original's store `mov byte [p+4],1` (out-list empty: the
// out record IS p) moves the in-list pointer there before it is read.
// The final block's type-check hook path is reached only when the final fetch of output element 0 differs from the first one (the type was
// just set to 1): driven by an ALIAS case where the first out record overlaps the out-list header (the original's own stores change count / first), not by
// a mock side effect. The field dword is 0 (a zeroed range) half of the time, else random (one random byte zeroed in a quarter of those).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0056e6c0.cpp"

namespace {
uint8_t* FUN_0056e6c0_g_obj = nullptr;
bool FUN_0056e6c0_g_null = false;
void* __fastcall FUN_0056e6c0_M424330(void* self, void*, uint32_t id) {
    lab::rec(0x00424330, self, id);
    return FUN_0056e6c0_g_null ? nullptr : FUN_0056e6c0_g_obj;
}
uint32_t __cdecl FUN_0056e6c0_HVf115(void* ecxv, uint32_t arg, uint32_t eaxIn) {
    lab::rec(115, ecxv, arg);
    const uint32_t r = lab::ret32();
    if (r % 4u == 0u) return eaxIn;
    return (r & 2u) ? (lab::ret32() & 0xFFFFFF00u) : (lab::ret32() | 0x10u);
}
__declspec(naked) void FUN_0056e6c0_MVf115() {     // __thiscall, one stack argument, RET 4
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call FUN_0056e6c0_HVf115
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl FUN_0056e6c0_HHook(uint32_t eaxIn) {
    lab::rec(0x006A8C88, nullptr, eaxIn);
    const uint32_t r = lab::ret32();
    return (r % 3u == 0u) ? eaxIn : lab::ret32();
}
__declspec(naked) void FUN_0056e6c0_MHook() {
    __asm {
        push eax
        call FUN_0056e6c0_HHook
        add  esp, 4
        ret
    }
}
void FUN_0056e6c0_List(lab::Rng& r, uint8_t* list, uint8_t* holder, uint8_t* records) {
    static const uint32_t cnt[] = {0u, 0u, 1u, 2u, 3u, 0xFFFFFFFFu};
    lab::putp(list, 0, holder);
    lab::put32(list, 4, r.below(4));
    lab::put32(list, 8, cnt[r.below(6)]);
    lab::putp(holder, 0, records);
    for (unsigned k = 0; k < 8; ++k) {
        const uint32_t t = r.below(5);
        records[k * 8 + 4] = t <= 1 ? 0u : t <= 3 ? 1u : static_cast<uint8_t>(r.u32() | 2u);
    }
}
} // namespace

LAB_TEST(0x0056E6C0, 300, FUN_0056e6c0) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x0056E6C0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&FUN_0056e6c0_M424330);
    cm.sites({0x0056E765});
    if (!cm.ok()) { c.fail("call mock setup failed"); return; }
    lab::MockVT vt;
    vt.set(115, (void*)&FUN_0056e6c0_MVf115);
    alignas(16) uint8_t p[0x10];
    alignas(256) uint8_t arena[0x200];
    alignas(16) uint8_t outArea[0x40];
    uint8_t* const outList = outArea + 0x20;
    alignas(16) uint8_t holders[3][0x10];
    alignas(16) uint8_t records[3][0x60];
    static alignas(16) uint8_t obj[0x1180];
    FUN_0056e6c0_g_obj = obj;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(p, sizeof p);
    sc.add(arena, sizeof arena);
    sc.add(outArea, sizeof outArea);
    for (int k = 0; k < 3; ++k) { sc.add(holders[k], sizeof holders[k]); sc.add(records[k], sizeof records[k]); }
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, p, sizeof p);
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, outArea, sizeof outArea);
        for (int k = 0; k < 3; ++k) { lab::fill(c.rng, holders[k], sizeof holders[k]); lab::fill(c.rng, records[k], sizeof records[k]); }
        lab::fill(c.rng, obj, 0x40);
        lab::fill(c.rng, obj + 0x1100, 0x80);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&FUN_0056e6c0_MHook)));
        lab::putp(obj, 0, vt.slot);
        // the field dword +0x113A: zero half of the time, else random with one byte zeroed now and then
        if (c.rng.coin()) memset(obj + 0x1138, 0, 0x30);
        else if (c.rng.below(4) == 0) obj[0x113A + c.rng.below(4)] = 0;
        FUN_0056e6c0_g_null = c.rng.below(6) == 0;
        const uint32_t low = c.rng.coin() ? 0x01u : (0x20u + c.rng.below(0xC0u));
        const uint32_t abase = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arena));
        uint8_t* inList = arena + ((low - abase) & 0xFFu);
        uint8_t* altList = arena + ((0x01u - abase) & 0xFFu);
        FUN_0056e6c0_List(c.rng, altList, holders[2], records[2]);
        FUN_0056e6c0_List(c.rng, inList, holders[0], records[0]);
        FUN_0056e6c0_List(c.rng, outList, holders[1], records[1]);
        if (c.rng.below(6) == 0) {
            // ALIAS case (see the header): first out record = outList+4, the original's own stores change count / first
            lab::putp(holders[1], 0, outList - 12);
            lab::put32(outList, 4, 2u);
            lab::put32(outList, 8, c.rng.u32() | 0x100u);
            outArea[0x18] = c.rng.coin() ? static_cast<uint8_t>(c.rng.u32() | 2u) : static_cast<uint8_t>(c.rng.below(2));
        }
        lab::putp(p, 4, inList);
        lab::putp(p, 8, outList);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); },
                  [&] { return h2::impl::FUN_0056e6c0(nullptr, nullptr, p); });
    }
}
