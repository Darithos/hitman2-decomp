// Differential test: ZItemTemplateContainer_vf192 (0x00478C80) against the original code (RET 4; EAX = AL 0/1 + bits 8..31 from the list iteration).
// Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): only +0x98 (engine block, ECX of 0x00424310) is used.
// Mocks:
//  * 0x00424310 (__thiscall, 1 arg): returns the scripted reference s_ref (also logs its argument = the result of vf177).
//  * arg object slot 177 (0x2C4, no stack arg): NAKED, logs its entry EAX (= the object's vtable pointer in the original) and sometimes returns it unchanged.
//  * list slot 18 (0x48, 1 arg: &it): writes the whole 12-byte iterator; slot 20 (0x50, 1 arg: &it): NAKED, writes the iterator (it[0] != 0 for a bounded number of calls), logs its entry EAX, and returns
//    the scripted item (sometimes s_ref: the hit), sometimes its entry EAX unchanged. The original's EAX at the vf20 call is the address of its own iterator local = entry ESP - 12
//    (a stack address): the test calls BOTH sides through a thunk that records the entry ESP, logs / returns stack-address values relative to it, and compares the relation exactly.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItemTemplateContainer_vf192.cpp"

namespace {
volatile uint32_t g_entryEsp = 0;
// `mov eax,K ; mov [g_entryEsp],esp ; jmp target`: sets the entry EAX and remembers the ESP the function was entered with (it points at the return address)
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
// a value that may be a stack address of the function under test: replace it by its offset from the entry ESP (equal on both sides), anything else is kept
uint32_t relStack(uint32_t v) {
    const int32_t d = static_cast<int32_t>(v - g_entryEsp);
    return (d > -0x100000 && d < 0x100000) ? (0x5C000000u ^ static_cast<uint32_t>(d)) : v;
}
// the returned EAX: bits 8..31 equal to those of (entry ESP - 12) -> marker (the AL byte is kept)
uint32_t normRet(uint32_t r) {
    return (((r ^ (g_entryEsp - 12u)) & 0xFFFFFF00u) == 0) ? (0x5D000000u | (r & 0xFFu)) : r;
}
uint32_t s_ref = 0;
int s_calls = 0;

uint32_t __cdecl H177(void* self, uint32_t eaxIn) {
    lab::rec(177, self, eaxIn);
    return (lab::ret32() % 3 == 0) ? eaxIn : lab::ret32();
}
__declspec(naked) void M177() {             // __thiscall, no stack args, plain RET; EAX passes through
    __asm {
        push eax
        push ecx
        call H177
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M424310(void* self, void*, uint32_t a) {
    lab::rec(0x00424310, self, a);
    return s_ref;
}
uint32_t __fastcall M18(void* self, void*, volatile uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl H20(void* self, uint32_t eaxIn, volatile uint32_t* it) {
    lab::rec(20, self, relStack(eaxIn));
    ++s_calls;
    const uint32_t r = lab::ret32();
    it[0] = (s_calls < 5 && (r & 3) != 0) ? (lab::ret32() | 1u) : 0u;
    it[1] = lab::ret32();
    it[2] = lab::ret32();
    switch ((r >> 2) % 4) {
        case 0: return eaxIn;
        case 1: return s_ref;
        default: return lab::ret32();
    }
}
__declspec(naked) void M20() {              // __thiscall, one stack arg (&it), RET 4; EAX passes through
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H20
        add  esp, 12
        ret  4
    }
}
}

LAB_TEST(0x00478C80, 125, ZItemTemplateContainer_vf192) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    typedef uint32_t(__fastcall * FnMine)(void*, void*, void*);
    EntryThunk origTh(0x00478C80);
    EntryThunk mineTh(reinterpret_cast<uintptr_t>(&h2::impl::ZItemTemplateContainer_vf192));
    const Fn original = reinterpret_cast<Fn>(origTh.code);
    const FnMine mine = reinterpret_cast<FnMine>(mineTh.code);
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&M424310);
    cm.sites({0x00478CA0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t arg[0x40];
    alignas(16) uint8_t list[0x40];
    lab::MockVT avt, lvt;
    avt.set(177, (void*)&M177);
    lvt.set(18, (void*)&M18);
    lvt.set(20, (void*)&M20);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    sc.add(list, sizeof list);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::fill(c.rng, list, sizeof list);
        sys.fill(c.rng);
        lab::putp(arg, 0, avt.slot);
        lab::putp(list, 0, lvt.slot);
        if (c.rng.below(6) == 0) lab::put32(self, 0x7C, 0); else lab::putp(self, 0x7C, list);
        s_ref = c.rng.u32();
        const uint32_t k = c.rng.u32();
        origTh.set(k);
        mineTh.set(k);
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed,
                  [&] { s_calls = 0; return normRet(original(self, arg)); },
                  [&] { s_calls = 0; return normRet(mine(self, nullptr, arg)); });
    }
}
