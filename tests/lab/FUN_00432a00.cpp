// Differential test: FUN_00432a00 (0x00432A00) against the original code. __thiscall with two stack arguments (RET 8); EAX = the result of the last virtual call (a1 vf86), entered with EAX = [a1].
// Mocks: node vf33 (+0x84) and 0x005BD0E0 (direct, RET 8, mocked at 0x00432AB2) fill the whole 36-byte matrix and 12-byte vector of the original's stack frame with scripted bytes (their addresses are
// not logged: they are stack addresses); this vf38 (+0x98), a1 vf85 (+0x154) and a1 vf86 (+0x158, naked pass-through of the entry EAX) log the CONTENT of both buffers, so a wrong buffer order or a
// wrong pointer shows up. One shared mock vtable for all objects. Cases: each list end either a node or the sentinel itself (skipped).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00432a00.cpp"

namespace {
void T32a00_fillbuf(uint32_t mat, uint32_t vec) {
    for (int i = 0; i < 9; ++i) lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(mat)), 4 * i, lab::ret32());
    for (int i = 0; i < 3; ++i) lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(vec)), 4 * i, lab::ret32());
}
void T32a00_logbuf(uint32_t mat, uint32_t vec) {
    for (int i = 0; i < 9; ++i) lab::g_env.log.push_back(lab::get32(reinterpret_cast<void*>(static_cast<uintptr_t>(mat)), 4 * i));
    for (int i = 0; i < 3; ++i) lab::g_env.log.push_back(lab::get32(reinterpret_cast<void*>(static_cast<uintptr_t>(vec)), 4 * i));
}
void __fastcall T32a00_M33(void* self, void*, uint32_t mat, uint32_t vec) { lab::rec(33u, self); T32a00_fillbuf(mat, vec); }
void __fastcall T32a00_M38(void* self, void*, uint32_t mat, uint32_t vec) { lab::rec(38u, self); T32a00_logbuf(mat, vec); }
void __fastcall T32a00_M85(void* self, void*, uint32_t n8, uint32_t mat, uint32_t vec) { lab::rec(85u, self, n8); T32a00_logbuf(mat, vec); }
void __fastcall T32a00_Mroot(void* self, void*, uint32_t mat, uint32_t vec) { lab::rec(0x005BD0E0u, self); T32a00_fillbuf(mat, vec); }
uint32_t __cdecl T32a00_H86(uint32_t eaxIn, void* ecxIn, uint32_t a2, uint32_t mat, uint32_t vec) {
    lab::rec(86u, ecxIn, a2);
    T32a00_logbuf(mat, vec);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T32a00_M86() { __asm { push dword ptr [esp + 12]
                                             push dword ptr [esp + 12]
                                             push dword ptr [esp + 12]
                                             push ecx
                                             push eax
                                             call T32a00_H86
                                             add  esp, 20
                                             ret  12 } }
} // namespace

LAB_TEST(0x00432A00, 239, FUN_00432a00) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00432A00;
    lab::CallMocks cm;
    cm.mock(0x005BD0E0, (void*)&T32a00_Mroot);
    cm.sites({0x00432AB2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x20], a1[0x20], a2[0x80], sen[0x30], n1[0x20], n2[0x20];
    static lab::MockVT vt;
    vt.set(33, (void*)&T32a00_M33);
    vt.set(38, (void*)&T32a00_M38);
    vt.set(85, (void*)&T32a00_M85);
    vt.set(86, (void*)&T32a00_M86);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    sc.add(a2, sizeof a2);
    sc.add(sen, sizeof sen);
    sc.add(n1, sizeof n1);
    sc.add(n2, sizeof n2);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        lab::fill(c.rng, a2, sizeof a2);
        lab::fill(c.rng, sen, sizeof sen);
        lab::fill(c.rng, n1, sizeof n1);
        lab::fill(c.rng, n2, sizeof n2);
        lab::putp(self, 0, vt.slot);
        lab::putp(a1, 0, vt.slot);
        lab::putp(n1, 0, vt.slot);
        lab::putp(n2, 0, vt.slot);
        lab::putp(a2, 0x54, sen);
        void* const pick[3] = {sen, n1, n2};
        lab::putp(sen, 0x1C, pick[c.rng.below(3)]);
        lab::putp(sen, 0x20, pick[c.rng.below(3)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00432a00(self, nullptr, a1, a2); });
    }
}
