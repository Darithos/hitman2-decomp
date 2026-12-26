// Differential test: ZSIGTE_Activate (0x004A2770, RET 4) against the original code, called with a chosen entry EAX AND EDX = 0 (the only caller's state, see the source header: the pushed
// vf48 argument then carries no junk in bits 8..31). Group object at this+0x78 with a mock vtable: slot 48 (one stack argument, RET 4), slots 12 and 11 (no stack argument): NAKED mocks
// that, like real callees, sometimes return WITHOUT writing EAX, sometimes only AL, sometimes all of EAX; the entry EAX of every call is logged (a missing preload shows up in the call
// log: vtable pointer for 48 and 12, the vf48 result for 11). The slot-48 mock sometimes replaces this+0x78 by a second group object, so the re-read of the field after the call is checked.
// EAX is compared in full on all three paths (no group -> the entry EAX; flag != 0 -> vf12 result; flag == 0 -> vf11 result).
#include "lab.h"
#include "../../src/engine/ZSIGTE_Activate.cpp"

namespace {
struct EaxEdx0Thunk {                         // mov eax,K ; xor edx,edx ; jmp original
    uint8_t* code;
    explicit EaxEdx0Thunk(uintptr_t original) {
        code = static_cast<uint8_t*>(VirtualAlloc(nullptr, 16, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        code[0] = 0xB8; *reinterpret_cast<uint32_t*>(code + 1) = 0;
        code[5] = 0x31; code[6] = 0xD2;
        code[7] = 0xE9; *reinterpret_cast<int32_t*>(code + 8) = static_cast<int32_t>(original - (reinterpret_cast<uintptr_t>(code) + 12));
    }
    ~EaxEdx0Thunk() { VirtualFree(code, 0, MEM_RELEASE); }
    void set(uint32_t eax) { *reinterpret_cast<uint32_t*>(code + 1) = eax; }
};
uint8_t* g_self = nullptr;
uint8_t* g_grp2 = nullptr;
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl H48(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a1) {
    lab::rec(slot, self, a1, eaxIn);
    if ((lab::ret32() & 3u) == 0) lab::putp(g_self, 0x78, g_grp2);       // the field the original re-reads after the call
    return PartialEax(eaxIn);
}
uint32_t __cdecl H0(uint32_t slot, uint32_t eaxIn, void* self) {
    lab::rec(slot, self, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M48() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       push 48
                                       call H48
                                       add  esp, 16
                                       ret  4 } }
__declspec(naked) void M12() { __asm { push ecx
                                       push eax
                                       push 12
                                       call H0
                                       add  esp, 12
                                       ret } }
__declspec(naked) void M11() { __asm { push ecx
                                       push eax
                                       push 11
                                       call H0
                                       add  esp, 12
                                       ret } }
} // namespace

LAB_TEST(0x004A2770, 59, ZSIGTE_Activate) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    EaxEdx0Thunk th(0x004A2770);
    const Fn original = reinterpret_cast<Fn>(static_cast<void*>(th.code));
    lab::MockVT vt1, vt2;
    for (lab::MockVT* v : {&vt1, &vt2}) {
        v->set(48, (void*)&M48);
        v->set(12, (void*)&M12);
        v->set(11, (void*)&M11);
    }
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t grp1[0x40];
    alignas(16) uint8_t grp2[0x40];
    g_self = self;
    g_grp2 = grp2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(grp1, sizeof grp1);
    sc.add(grp2, sizeof grp2);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, grp1, sizeof grp1);
        lab::fill(c.rng, grp2, sizeof grp2);
        lab::putp(grp1, 0, vt1.slot);
        lab::putp(grp2, 0, vt2.slot);
        lab::putp(self, 0x78, (i % 5 == 0) ? nullptr : grp1);
        uint32_t flag = c.rng.u32();
        if (i % 2 == 0) flag = 0;
        if (i % 7 == 1) flag = 1;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::ZSIGTE_Activate(self, k, flag); });
    }
}
