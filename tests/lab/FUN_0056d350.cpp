// Differential test: FUN_0056d350 (0x0056D350) against the original code. __stdcall(p), RET 4, ECX / EDX not read (random in both runs).
// Written by hand after the model tests/lab/FUN_0056e590.cpp; every mock is this file's own.
//   0x00424330  __thiscall(ECX = [[0x006A8C64]+0x98], id), RET 4 (a thunk to 0x00428470, which writes EAX on every path): mocked at site 0x0056D3A8;
//               logs ECX and id, returns the object block or null (1 in 5)
//   vf115       slot 115 (+0x1CC) of that object, one stack argument (0x2007D0): naked mock, logs ECX, the argument and its entry EAX, returns its entry EAX
//               a quarter of the time, else a random dword with AL = 0 or non-zero; pops 4 (every vtable with the slot)
//   vf337       slot 337 (+0x544), no argument: naked pass-through mock, logs ECX and its entry EAX, returns the entry EAX, 0 or a random dword
//   [0x006A8C88] the null-handler hook: a naked mock (no argument, plain RET) that logs its entry EAX (= its own address) and returns it a third of the
//               time, else a random dword; always set (the INT3 paths of a null hook are not driven: cov_waiver, rule (aa))
// Parameter fixture: p = { value dword, in-list*, out-list* }; a list = { holder*, first, count }, holder -> records (8 bytes: value, type byte).
// The in-list sits in a 256-aligned arena at low address byte 0x00, 0x01 or a random byte >= 0x20 (the hook path uses p itself as the record: its
// type byte = the low byte of the in-list pointer).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0056d350.cpp"

namespace {
uint8_t* FUN_0056d350_g_obj = nullptr;
bool FUN_0056d350_g_null = false;
void* __fastcall FUN_0056d350_M424330(void* self, void*, uint32_t id) {
    lab::rec(0x00424330, self, id);
    return FUN_0056d350_g_null ? nullptr : FUN_0056d350_g_obj;
}
uint32_t __cdecl FUN_0056d350_HVf115(void* ecxv, uint32_t arg, uint32_t eaxIn) {
    lab::rec(115, ecxv, arg, eaxIn);
    const uint32_t r = lab::ret32();
    if (r % 4u == 0u) return eaxIn;
    return (r & 2u) ? (lab::ret32() & 0xFFFFFF00u) : (lab::ret32() | 0x10u);
}
__declspec(naked) void FUN_0056d350_MVf115() {     // __thiscall, one stack argument, RET 4
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call FUN_0056d350_HVf115
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl FUN_0056d350_HVf337(void* ecxv, uint32_t eaxIn) {
    lab::rec(337, ecxv, eaxIn);
    const uint32_t r = lab::ret32() % 4u;
    if (r == 0u) return eaxIn;
    if (r == 1u) return 0u;
    return lab::ret32();
}
__declspec(naked) void FUN_0056d350_MVf337() {     // __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        call FUN_0056d350_HVf337
        add  esp, 8
        ret
    }
}
uint32_t __cdecl FUN_0056d350_HHook(uint32_t eaxIn) {
    lab::rec(0x006A8C88, nullptr, eaxIn);
    const uint32_t r = lab::ret32();
    return (r % 3u == 0u) ? eaxIn : lab::ret32();
}
__declspec(naked) void FUN_0056d350_MHook() {
    __asm {
        push eax
        call FUN_0056d350_HHook
        add  esp, 4
        ret
    }
}
void FUN_0056d350_List(lab::Rng& r, uint8_t* list, uint8_t* holder, uint8_t* records) {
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

LAB_TEST(0x0056D350, 317, FUN_0056d350) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x0056D350;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&FUN_0056d350_M424330);
    cm.sites({0x0056D3A8});
    if (!cm.ok()) { c.fail("call mock setup failed"); return; }
    lab::MockVT vt;
    vt.set(115, (void*)&FUN_0056d350_MVf115);
    vt.set(337, (void*)&FUN_0056d350_MVf337);
    alignas(16) uint8_t p[0x10];
    alignas(256) uint8_t arena[0x200];
    alignas(16) uint8_t outList[0x10];
    alignas(16) uint8_t holders[2][0x10];
    alignas(16) uint8_t records[2][0x60];
    alignas(16) uint8_t obj[0x40];
    FUN_0056d350_g_obj = obj;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(p, sizeof p);
    sc.add(arena, sizeof arena);
    sc.add(outList, sizeof outList);
    for (int k = 0; k < 2; ++k) { sc.add(holders[k], sizeof holders[k]); sc.add(records[k], sizeof records[k]); }
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, p, sizeof p);
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, outList, sizeof outList);
        for (int k = 0; k < 2; ++k) { lab::fill(c.rng, holders[k], sizeof holders[k]); lab::fill(c.rng, records[k], sizeof records[k]); }
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&FUN_0056d350_MHook)));
        lab::putp(obj, 0, vt.slot);
        FUN_0056d350_g_null = c.rng.below(5) == 0;
        const uint32_t sel = c.rng.below(3);
        const uint32_t low = sel == 0 ? 0x00u : sel == 1 ? 0x01u : (0x20u + c.rng.below(0xC0u));
        const uint32_t abase = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arena));
        uint8_t* inList = arena + ((low - abase) & 0xFFu);
        FUN_0056d350_List(c.rng, inList, holders[0], records[0]);
        FUN_0056d350_List(c.rng, outList, holders[1], records[1]);
        lab::putp(p, 4, inList);
        lab::putp(p, 8, outList);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); },
                  [&] { return h2::impl::FUN_0056d350(nullptr, nullptr, p); });
    }
}
