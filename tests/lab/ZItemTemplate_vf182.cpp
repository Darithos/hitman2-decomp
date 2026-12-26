// Differential test: ZItemTemplate_vf182 (0x00472EA0) against the original code (RET 8; EAX = AL 0/1 + bits 8..31: entry EAX / the vf21 result / 0).
// Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): only +0x98 (engine block, ECX of 0x00424330) is used.
// Entry EAX: both sides are called through a thunk that sets EAX = K and records the entry ESP (the original's EAX at the later vf21 calls is the address of its iterator local = entry ESP - 12,
// a stack address: the mock logs / the test compares such values relative to the entry ESP, exactly, see ZItemTemplateContainer_vf192).
// Mocks:
//  * 0x00424330 (__thiscall, 1 arg): a pointer from {null, res0, res1} (res+4 = a name pointer or 0). 0x00619070 (__cdecl, 2 args): 0 for about a third of the calls.
//  * list slot 18 (0x48, 1 arg: &it): writes the 12-byte iterator. Slot 21 (0x54, 1 arg: &it, RET 4): NAKED, writes the iterator (it[0] sometimes = the key), logs its entry EAX, and returns an item
//    pointer, null (always after 6 calls), or its entry EAX unchanged (the list's vtable pointer at the first call, a stack address at the later ones).
// Paths: list == 0 (entry EAX), first vf21 null, key mismatch, name == 0, 0x424330 null, name pointer 0 (default string address), compare hit/miss.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItemTemplate_vf182.cpp"

namespace {
volatile uint32_t g_entryEsp = 0;
struct EntryThunk {
    uint8_t* code;
    explicit EntryThunk(uintptr_t target) {
        code = static_cast<uint8_t*>(VirtualAlloc(nullptr, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        code[0] = 0xB8; *reinterpret_cast<uint32_t*>(code + 1) = 0;
        code[5] = 0x89; code[6] = 0x25; *reinterpret_cast<uint32_t*>(code + 7) = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&g_entryEsp));
        code[11] = 0xE9; *reinterpret_cast<int32_t*>(code + 12) = static_cast<int32_t>(target - (reinterpret_cast<uintptr_t>(code) + 16));
    }
    ~EntryThunk() { VirtualFree(code, 0, MEM_RELEASE); }
    EntryThunk(const EntryThunk&) = delete;
    EntryThunk& operator=(const EntryThunk&) = delete;
    void set(uint32_t eax) { *reinterpret_cast<uint32_t*>(code + 1) = eax; }
};
uint32_t relStack(uint32_t v) {
    const int32_t d = static_cast<int32_t>(v - g_entryEsp);
    return (d > -0x100000 && d < 0x100000) ? (0x5C000000u ^ static_cast<uint32_t>(d)) : v;
}
uint32_t normRet(uint32_t r) {
    return (((r ^ (g_entryEsp - 12u)) & 0xFFFFFF00u) == 0) ? (0x5D000000u | (r & 0xFFu)) : r;
}
uint32_t s_key = 0;
int s_calls = 0;
void* s_items[3] = {};

uint32_t __fastcall M18(void* self, void*, volatile uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl H21(void* self, uint32_t eaxIn, volatile uint32_t* it) {
    lab::rec(21, self, relStack(eaxIn));
    ++s_calls;
    const uint32_t r = lab::ret32();
    it[0] = (r & 8) ? s_key : lab::ret32();
    it[1] = lab::ret32();
    it[2] = lab::ret32();
    if (s_calls > 6) return 0u;
    switch (r % 5) {
        case 0: return eaxIn;
        case 1: return 0u;
        default: return (uint32_t)(uintptr_t)s_items[(r >> 4) % 3];
    }
}
__declspec(naked) void M21() {              // __thiscall, one stack arg (&it), RET 4; EAX passes through
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H21
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl M619070(const void* a, const void* b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (lab::ret32() | 1u);
}
}

LAB_TEST(0x00472EA0, 148, ZItemTemplate_vf182) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const void*);
    typedef uint32_t(__fastcall * FnMine)(void*, uint32_t, uint32_t, const void*);
    EntryThunk origTh(0x00472EA0);
    EntryThunk mineTh(reinterpret_cast<uintptr_t>(&h2::impl::ZItemTemplate_vf182));
    const Fn original = reinterpret_cast<Fn>(origTh.code);
    const FnMine mine = reinterpret_cast<FnMine>(mineTh.code);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x00619070, (void*)&M619070);
    cm.sites({0x00472EEA, 0x00472F01});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t list[0x40];
    alignas(16) uint8_t item0[0x20], item1[0x20], item2[0x20];
    alignas(16) uint8_t res0[0x20], res1[0x20];
    alignas(16) uint8_t nm0[0x10], nm1[0x10], str[0x10];
    lab::MockVT lvt;
    lvt.set(18, (void*)&M18);
    lvt.set(21, (void*)&M21);
    s_items[0] = item0; s_items[1] = item1; s_items[2] = item2;
    lab::g_retPtrs = {nullptr, res0, res1, res0};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(item0, sizeof item0); sc.add(item1, sizeof item1); sc.add(item2, sizeof item2);
    sc.add(res0, sizeof res0); sc.add(res1, sizeof res1);
    sc.add(nm0, sizeof nm0); sc.add(nm1, sizeof nm1); sc.add(str, sizeof str);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        uint8_t* items[3] = {item0, item1, item2};
        for (uint8_t* it : items) lab::fill(c.rng, it, 0x20);
        lab::fill(c.rng, res0, sizeof res0); lab::fill(c.rng, res1, sizeof res1);
        lab::fill(c.rng, nm0, sizeof nm0); lab::fill(c.rng, nm1, sizeof nm1); lab::fill(c.rng, str, sizeof str);
        sys.fill(c.rng);
        lab::putp(list, 0, lvt.slot);
        if (c.rng.below(6) == 0) lab::put32(self, 0x70, 0); else lab::putp(self, 0x70, list);
        s_key = c.rng.u32();
        for (uint8_t* it : items) if (c.rng.below(2) == 0) lab::put32(it, 0, s_key);
        lab::putp(res0, 4, c.rng.below(3) == 0 ? nullptr : (const void*)nm0);
        lab::putp(res1, 4, c.rng.below(3) == 0 ? nullptr : (const void*)nm1);
        const void* name = (c.rng.below(4) == 0) ? nullptr : (const void*)str;
        const uint32_t k = c.rng.u32();
        origTh.set(k);
        mineTh.set(k);
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed,
                  [&] { s_calls = 0; return normRet(original(self, s_key, name)); },
                  [&] { s_calls = 0; return normRet(mine(self, k, s_key, name)); });
    }
}
