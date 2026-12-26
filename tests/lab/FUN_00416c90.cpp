// Differential test: FUN_00416c90 (0x00416C90, __thiscall: this in ECX + 3 stack arguments code / data / size, RET 0xC; 255 bytes) against the
// original. The original is entered with a random EAX = K, ours with K in EDX (entryEax) and junk in EAX (rule (bf)); full EAX compared.
// this: [+0x1898] byte drawn 0 / random, [+0x7D4] drawn 0 / random; MockVT slot 61 (+0xF4): NAKED mock popping 1, logs ECX, the argument, EDX,
// (EDX / entry EAX not compared: not inputs of a __thiscall method, and vf61's result is unused). code drawn 0..12 and random (every jump-table index 0..9 of code-1, below and above), data drawn null / the src block,
// size 0..0x40 (the copy block holds 0x48).
// 0x004DFA10 (sites 0x00416CB4 / 0x00416CF2; cdecl, 1 argument, ECX not an input): logs the size, returns the packet block on its first call of
// a run and the copy block on its second.
// IAT 0x0063B24C (SendMessageA) and 0x0063B248 (PostMessageA) patched with __stdcall 4-argument mocks that log the arguments and the packet's two
// dwords (restored afterwards; the real APIs never run). PostMessageA returns 0 in half of the calls (the retry loop), SendMessageA a random dword.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00416c90.cpp"

namespace {
uint8_t* v6c9_pkt;
uint8_t* v6c9_copy;
int v6c9_n;
void* __cdecl v6c9_New(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return (v6c9_n++ == 0) ? (void*)v6c9_pkt : (void*)v6c9_copy;
}
void __cdecl v6c9_Log(uint32_t id, uint32_t h, uint32_t m, uint32_t w, uint8_t* l) {
    uint32_t p0 = 0, p1 = 0;
    if (l == v6c9_pkt) { memcpy(&p0, l, 4); memcpy(&p1, l + 4, 4); }
    lab::rec(id, nullptr, h, m, w, (uint32_t)(uintptr_t)l, p0, p1);
}
uint32_t __stdcall v6c9_Send(uint32_t h, uint32_t m, uint32_t w, uint8_t* l) {
    v6c9_Log(0x0063B24C, h, m, w, l);
    return lab::ret32();
}
uint32_t __stdcall v6c9_Post(uint32_t h, uint32_t m, uint32_t w, uint8_t* l) {
    v6c9_Log(0x0063B248, h, m, w, l);
    return (lab::ret32() & 1) ? 0u : (lab::ret32() | 1u);
}
uint32_t __cdecl v6c9_V61(uint32_t /*eaxIn*/, void* ecxIn, uint32_t /*edxIn*/, uint32_t x) {
    lab::rec(61, ecxIn, x);  // EDX / EAX are not inputs of a __thiscall method and vf61's result is not used: not compared
    return lab::ret32();
}
__declspec(naked) void v6c9_M61() { __asm { push dword ptr [esp + 4]
                                            push edx
                                            push ecx
                                            push eax
                                            call v6c9_V61
                                            add  esp, 16
                                            ret  4 } }
struct v6c9_Iat {
    uintptr_t slot; uint32_t old;
    v6c9_Iat(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~v6c9_Iat() { memcpy((void*)slot, &old, 4); }
};
__declspec(noinline) uint32_t v6c9_Drive(void* fn, void* ecxv, uint32_t edxv, uint32_t eaxv, uint32_t a1, void* a2, uint32_t a3) {
    uint32_t r;
    v6c9_n = 0;
    __asm {
        push ebx
        push esi
        push edi
        mov  ebx, fn
        push a3
        push a2
        push a1
        mov  ecx, ecxv
        mov  edx, edxv
        mov  eax, eaxv
        call ebx
        pop  edi
        pop  esi
        pop  ebx
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x00416C90, 255, FUN_00416c90) {
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&v6c9_New);
    cm.sites({0x00416CB4, 0x00416CF2});
    if (!cm.ok()) c.fail("call mock setup failed");
    v6c9_Iat sendP(0x0063B24C, (void*)&v6c9_Send);
    v6c9_Iat postP(0x0063B248, (void*)&v6c9_Post);
    lab::MockVT tvt;
    tvt.set(61, (void*)&v6c9_M61);
    static uint8_t self[0x1900];
    alignas(16) uint8_t pkt[0x10], copy[0x48], src[0x48];
    v6c9_pkt = pkt;
    v6c9_copy = copy;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pkt, sizeof pkt);
    sc.add(copy, sizeof copy);
    sc.add(src, sizeof src);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pkt, sizeof pkt);
        lab::fill(c.rng, copy, sizeof copy);
        lab::fill(c.rng, src, sizeof src);
        lab::putp(self, 0, tvt.slot);
        if (c.rng.below(8) == 0) self[0x1898] = 0;
        if (c.rng.below(8) == 0) lab::put32(self, 0x7D4, 0);
        const uint32_t code = c.rng.below(8) == 0 ? c.rng.u32() : c.rng.below(13);
        void* data = c.rng.below(4) == 0 ? nullptr : (void*)src;
        const uint32_t size = c.rng.below(0x41);
        const uint32_t k = c.rng.u32(), junk = c.rng.u32(), edxo = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return v6c9_Drive((void*)0x00416C90, self, edxo, k, code, data, size); },
                  [&] { return v6c9_Drive((void*)&h2::impl::FUN_00416c90, self, k, junk, code, data, size); });
    }
}
