// Differential test: CCutSequenceList_LoadInit (0x004903F0), __thiscall with 1 stack argument (DBREAD* stream, RET 4).
// Mocks (each logs ECX and its arguments):
//   0x005C1330 "read int" / 0x005C1430 "read unsigned" (__thiscall on the stream, RET 0): log the stream's data pointer, advance it by 5 bytes (a 4-byte
//     item, as the real ones do for that item type) and return a scripted value (zero about half of the time for 0x005C1330).
//   0x005C1240 "read float" (__thiscall, RET 0, ST0): a naked stub that logs ECX and the data pointer, advances it by 5 and loads a scripted float into ST0
//     (ordinary values, 0, -0, quiet NaN, infinities, denormals).
//   0x004206E0 RegisterZMsg (__thiscall, RET 16): MockU32 with 4 arguments.   0x00422270 GetSceneCom (__thiscall, RET 0): logs ECX, returns the com block.
//   0x004DFA10 operator new (__cdecl, 1 argument): logs the size, returns the first / second of two fresh 0x50-byte buffers (compared in the post-state).
//   [[this+0x6E]+0x18]->vf5 (+0x14, RET 0): logs ECX, returns the count n from {-3, 0, 1, 2, 5, 17, 0x50, 0x80000000, ...}.
//   com->vf23 (+0x5C, RET 12): MockU32 with 3 arguments.
//   [g_pSysInterface+0x1704]->vf3 (+0xC, RET 12): a NAKED pass-through that logs ECX, its 3 arguments and its entry EAX, and returns that EAX unchanged /
//     with AL replaced / random (callee-EAX rule: a missing preload fails).
// Cases: the type byte of the 7th stream item 3 / 0x43 / 0xC3 / 2 / 0x82 / 0xFF / random and of the 8th 2 / 0x42 / 3 / random, so both optional reads run
// alone, together and not at all; counts <= 0, 1, small, 0x50 (the loop at its longest). Globals: g_pSysInterface (sysif fixture), 0x006AC664 (random).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CCutSequenceList_LoadInit.cpp"

namespace {
alignas(16) uint8_t cut_self[0x140];
alignas(16) uint8_t cut_stream[0x10];
alignas(16) uint8_t cut_data[0x40];
alignas(16) uint8_t cut_o1[0x20];
alignas(16) uint8_t cut_o2[0x10];
alignas(16) uint8_t cut_com[0x10];
alignas(16) uint8_t cut_prof[0x10];
alignas(16) uint8_t cut_bufA[0x50];
alignas(16) uint8_t cut_bufB[0x50];
uint32_t cut_fbits = 0;
int cut_newIdx = 0;

uint32_t cut_advance(void* stream) {
    const uint32_t p = lab::get32(stream, 0);
    lab::put32(stream, 0, p + 5);
    return p;
}
uint32_t __fastcall cut_ReadInt(void* self, void*) {
    lab::rec(0x005C1330u, self, cut_advance(self));
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall cut_ReadU(void* self, void*) {
    lab::rec(0x005C1430u, self, cut_advance(self));
    return lab::ret32();
}
uint32_t __cdecl cut_ReadFLog(uint32_t ecxIn) {
    void* s = (void*)(uintptr_t)ecxIn;
    lab::rec(0x005C1240u, s, cut_advance(s));
    static const float k[] = {0.0f, -0.0f, 1.0f, -2.5f, 1234.5f, 1.0e-3f};
    const uint32_t q = lab::ret32() % 10u;
    if (q < 6) std::memcpy(&cut_fbits, &k[q], 4);
    else if (q == 6) cut_fbits = 0x7FC00000u | (lab::ret32() & 0x003FFFFFu);
    else if (q == 7) cut_fbits = (lab::ret32() & 1) ? 0x7F800000u : 0xFF800000u;
    else if (q == 8) cut_fbits = lab::ret32() & 0x807FFFFFu;          // denormal / zero
    else cut_fbits = (lab::ret32() & 0xBFFFFFFFu);                     // finite, any sign
    return lab::ret32();
}
__declspec(naked) void cut_ReadF() {
    __asm {
        push ecx
        call cut_ReadFLog
        add  esp, 4
        fld  dword ptr [cut_fbits]
        ret
    }
}
void* __fastcall cut_GetSceneCom(void* self, void*) {
    lab::rec(0x00422270u, self);
    return cut_com;
}
void* __cdecl cut_New(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    return (cut_newIdx++ == 0) ? (void*)cut_bufA : (void*)cut_bufB;
}
uint32_t __fastcall cut_Count(void* self, void*) {
    lab::rec(5u, self);
    static const uint32_t k[] = {0xFFFFFFFDu, 0u, 1u, 2u, 5u, 17u, 0x50u, 0x80000000u, 0x4Fu, 3u};
    return k[lab::ret32() % 10u];
}
uint32_t __cdecl cut_s3_log(uint32_t eaxIn, uint32_t ecxIn, const uint32_t* a) {
    lab::rec(0x00490841u, (void*)(uintptr_t)ecxIn, a[0], a[1], a[2], eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void cut_s3_mock() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push ecx
        push eax
        call cut_s3_log
        add  esp, 12
        ret  12
    }
}
} // namespace

LAB_TEST(0x004903F0, 1113, CCutSequenceList_LoadInit) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x004903F0;
    lab::CallMocks cm;
    cm.mock(0x005C1330, (void*)&cut_ReadInt);
    cm.mock(0x005C1430, (void*)&cut_ReadU);
    cm.mock(0x005C1240, (void*)&cut_ReadF);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x004DFA10, (void*)&cut_New);
    cm.mock(0x00422270, (void*)&cut_GetSceneCom);
    cm.sites({0x004903FA, 0x0049040C, 0x0049041E, 0x00490430, 0x0049043D, 0x0049044F, 0x00490473, 0x0049049A, 0x004904C9, 0x004904EE, 0x00490514,
              0x0049053A, 0x0049055F, 0x00490588, 0x004905B1, 0x004905D9, 0x00490602, 0x0049062B, 0x00490653, 0x0049067C, 0x004906A5, 0x004906CD,
              0x004906F6, 0x0049071F, 0x00490747, 0x00490770, 0x00490799, 0x004907B7, 0x004907C9, 0x0049080D});
    if (!cm.ok()) c.fail("call mock setup failed");

    lab::MockVT vtO2, vtCom, vtProf;
    vtO2.set(5, (void*)&cut_Count);
    vtCom.set(23, (void*)&lab::MockU32<23, uint32_t, uint32_t, uint32_t>::fn);
    vtProf.set(3, (void*)&cut_s3_mock);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(cut_self, sizeof cut_self);
    sc.add(cut_stream, sizeof cut_stream);
    sc.add(cut_data, sizeof cut_data);
    sc.add(cut_o1, sizeof cut_o1);
    sc.add(cut_o2, sizeof cut_o2);
    sc.add(cut_com, sizeof cut_com);
    sc.add(cut_prof, sizeof cut_prof);
    sc.add(cut_bufA, sizeof cut_bufA);
    sc.add(cut_bufB, sizeof cut_bufB);
    sys.declare(sc);
    sc.global(0x006AC664, 4);

    static const uint8_t kT7[] = {3, 0x43, 0xC3, 2, 0x82, 0xFF, 1};
    static const uint8_t kT8[] = {2, 0x42, 0xC2, 3, 0xFF};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, cut_self, sizeof cut_self);
        lab::fill(c.rng, cut_stream, sizeof cut_stream);
        lab::fill(c.rng, cut_data, sizeof cut_data);
        lab::fill(c.rng, cut_o1, sizeof cut_o1);
        lab::fill(c.rng, cut_o2, sizeof cut_o2);
        lab::fill(c.rng, cut_com, sizeof cut_com);
        lab::fill(c.rng, cut_prof, sizeof cut_prof);
        lab::fill(c.rng, cut_bufA, sizeof cut_bufA);
        lab::fill(c.rng, cut_bufB, sizeof cut_bufB);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(cut_stream, 0, cut_data);
        lab::putp(cut_self, 0x6E, cut_o1);
        lab::putp(cut_o1, 0x18, cut_o2);
        lab::putp(cut_o2, 0, vtO2.slot);
        lab::putp(cut_com, 0, vtCom.slot);
        lab::putp(cut_prof, 0, vtProf.slot);
        lab::putp(sys.blk, 0x1704, cut_prof);
        const uint32_t q7 = c.rng.below(9);
        if (q7 < 7) cut_data[30] = kT7[q7];
        const uint32_t q8 = c.rng.below(7);
        if (q8 < 5) cut_data[35] = kT8[q8];
        if (c.rng.below(4) == 0) cut_data[35] = cut_data[30];
        void* const stream = cut_stream;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { cut_newIdx = 0; return original(cut_self, nullptr, stream); },
                  [&] { cut_newIdx = 0; return h2::impl::CCutSequenceList_LoadInit(cut_self, nullptr, stream); });
    }
}
