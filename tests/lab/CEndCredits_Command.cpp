// Differential test: CEndCredits_Command (0x00551260, __thiscall, (id, record), RET 8) against the original code. The id is compared as a WORD (upper half random) with the word at this+0x9C
// (equal / not equal), then with 0x8000 (also with this+0x9C == 0x8000: the first branch wins). Virtual slots of this: 33 (+0x84, returns one of two objects), 34 (+0x88, one argument, a NAKED
// pass-through: AL = 0 at entry, returns entry EAX / only AL replaced / random; only AL is tested); the objects' slot 184 (+0x2E0, one argument). The record's byte +0x10 is written exactly
// when AL != 0. EAX (always 0) compared in full.
#include "lab.h"
#include "../../src/game/CEndCredits_Command.cpp"

namespace {
alignas(16) uint8_t g_objA[0x40];
alignas(16) uint8_t g_objB[0x40];
uint32_t __cdecl CEC_H33(void* self) {
    lab::rec(33, self);
    return (uint32_t)(uintptr_t)((lab::ret32() & 1) ? g_objA : g_objB);
}
uint32_t __cdecl CEC_H34(uint32_t eaxIn, void* self, void* a) {
    lab::rec(34, self, a, eaxIn & 0xFFu);   // only AL of the entry EAX matters (the upper bits are the caller's junk: `mov ax,[esp+4]` keeps them)
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return (eaxIn & 0xFFFFFF00u) | 1u;
        default: return lab::ret32();
    }
}
uint32_t __fastcall CEC_M33(void* self, void*) { return CEC_H33(self); }
__declspec(naked) void CEC_M34() { __asm { push dword ptr [esp + 4]
                                          push ecx
                                          push eax
                                          call CEC_H34
                                          add  esp, 12
                                          ret  4 } }
} // namespace

LAB_TEST(0x00551260, 82, CEndCredits_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x00551260;
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(33, (void*)&CEC_M33);
    vtSelf.set(34, (void*)&CEC_M34);
    vtObj.set(184, (void*)&lab::MockU32<184, uint32_t>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t rec[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    sc.add(g_objA, sizeof g_objA);
    sc.add(g_objB, sizeof g_objB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, g_objA, sizeof g_objA);
        lab::fill(c.rng, g_objB, sizeof g_objB);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(g_objA, 0, vtObj.slot);
        lab::putp(g_objB, 0, vtObj.slot);
        uint32_t id;
        const uint32_t hi = c.rng.u32() & 0xFFFF0000u;
        switch (c.rng.below(6)) {
            case 0: id = hi | (lab::get32(self, 0x9C) & 0xFFFFu); break;                         // equal to the stored word
            case 1: id = hi | 0x8000u; break;
            case 2: { id = hi | 0x8000u; self[0x9C] = 0; self[0x9D] = 0x80; break; }             // stored word == 0x8000 too
            case 3: id = hi | ((lab::get32(self, 0x9C) + 1u) & 0xFFFFu); break;                  // differs by one
            default: id = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, rec); }, [&] { return h2::impl::CEndCredits_Command(self, nullptr, id, rec); });
    }
}
