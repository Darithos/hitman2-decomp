// Differential test: ZHITMAN2_vf241 (0x00517480, a MESSAGE HANDLER) against the original code. Lab v2 + g_pSysInterface fixture (sysif.h: the engine block is the ECX of 0x41CBC0). All 18 direct
// call sites are mocked: 0x41CBC0 (AL scripted, upper EAX bits random: the original only tests AL), 0x4DFA10 (cdecl allocator: a block or NULL), 0x525440 (4 stack args, RET 16) and 0x5243C0
// (7 stack args, RET 0x1C) - the object constructors; both log ECX and every argument and return a random full EAX (= the function's result), 0x480A70 (base handler, 1 arg, RET 4),
// 0x525890 (plain RET). The original PRE-PUSHES the constructors' 4th argument before the vf306/vf307 calls (those are `lea eax,[ecx+off]; ret` with no stack args): the 306/307 mocks are
// plain-RET mocks, so the stack stays balanced exactly as in the game, and the constructor mock logs that 4th argument (edi / 0 / [this+0xE44]).
// Virtual slots: `this` (vtT): 206 (1 arg), 306, 307, 308, 310, 311 (0 args; results: pool objects or null - null for 311 only where the original tolerates it); the pool objects (vtG, shared by the objects
// of unknown class): 177, 196, 203 are NAKED pass-through mocks that return their entry EAX (r308 / r310 / the vtable pointer / the previous result: exactly what the original has in EAX at each of
// those calls) about half of the time, so the preload thunks are needed for the full path equality. Messages: 0xC, 0xD, 0x10000009, 0x1000000A and others (0, 0xB, 0xE, 0x10000008, 0x1000000B,
// 0xFFFFFFFF, random). The 22-byte REPE CMPSB compare: pool objects point at a string equal to the 22 bytes at 0x68CAFC, a string differing in one byte (every position), or null (the
// original then compares the 22 bytes at 0x684A94). Not drivable (null dereference in the original): EBP (vf311) == 0 on the 0xD paths, a null vf203 result.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZHITMAN2_vf241.cpp"

namespace {
uint8_t* g_G[6];
uint8_t* g_allocBlk = nullptr;
bool g_al = false, g_vzero = false, g_nullOK = false, g_allocNull = false;
bool isObj(uint32_t v) { for (uint8_t* o : g_G) if ((uint32_t)(uintptr_t)o == v) return true; return false; }
inline uint32_t G(unsigned i) { return (uint32_t)(uintptr_t)g_G[i % 6]; }

uint32_t __fastcall M41(void* self, void*) { lab::rec(0x0041CBC0u, self); const uint32_t r = lab::ret32(); return (lab::ret32() & 0xFFFFFF00u) | (g_al ? (1u + ((r >> 8) & 0x7E)) : 0u); }
uint32_t __cdecl M_Alloc(uint32_t size) { lab::rec(0x004DFA10u, nullptr, size); return g_allocNull ? 0u : (uint32_t)(uintptr_t)g_allocBlk; }
uint32_t __fastcall M308(void* self, void*) { lab::rec(308, self); const uint32_t r = lab::ret32(); return (r & 3) ? G(0) : 0u; }
uint32_t __fastcall M311(void* self, void*) { lab::rec(311, self); const uint32_t r = lab::ret32(); return (g_nullOK && (r & 3) == 0) ? 0u : G(1 + ((r >> 2) % 5)); }
uint32_t __fastcall M310(void* self, void*) { lab::rec(310, self); const uint32_t r = lab::ret32(); return ((r & 3) == 0) ? 0u : G(1 + ((r >> 2) % 5)); }

uint32_t __cdecl H177(uint32_t ecx, uint32_t eaxIn) {
    lab::rec(177, (void*)(uintptr_t)ecx);
    const uint32_t r = lab::ret32();
    if (ecx == G(0)) {                                                 // the v call on the vf308 object
        if ((r & 1) && !g_vzero) return eaxIn;                          // returns without writing EAX: EAX = the object (non-zero)
        return g_vzero ? 0u : (r | 2u);
    }
    if (r & 1) return eaxIn;                                            // EBP.vf177 on the null-string path: EAX = the vtable pointer (its [+4] is the slot-1 mock address: non-null)
    return G(1 + ((r >> 1) % 5));
}
__declspec(naked) void M177() { __asm { push eax
                                          push ecx
                                          call H177
                                          add  esp, 8
                                          ret } }
uint32_t __cdecl H196(uint32_t ecx, uint32_t eaxIn) {
    lab::rec(196, (void*)(uintptr_t)ecx);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                            // entry EAX = the receiver object (non-zero, != 1)
    switch ((r >> 1) & 3) { case 0: return 0u; case 1: return 1u; case 2: return G((r >> 4) % 6); default: return (lab::ret32() | 2u); }
}
__declspec(naked) void M196() { __asm { push eax
                                          push ecx
                                          call H196
                                          add  esp, 8
                                          ret } }
uint32_t __cdecl H203(uint32_t ecx, uint32_t eaxIn) {
    lab::rec(203, (void*)(uintptr_t)ecx);
    const uint32_t r = lab::ret32();
    if ((r & 1) && isObj(eaxIn)) return eaxIn;                          // leak: only when the entry EAX is a usable object
    return G((r >> 1) % 6);
}
__declspec(naked) void M203() { __asm { push eax
                                          push ecx
                                          call H203
                                          add  esp, 8
                                          ret } }
}

LAB_TEST(0x00517480, 837, ZHITMAN2_vf241) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00517480;
    lab::CallMocks cm;
    cm.mock(0x0041CBC0, (void*)&M41);
    cm.mock(0x004DFA10, (void*)&M_Alloc);
    cm.mock(0x00525440, (void*)&lab::MockU32<0x00525440, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x005243C0, (void*)&lab::MockU32<0x005243C0, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00480A70, (void*)&lab::MockU32<0x00480A70, uint32_t>::fn);
    cm.mock(0x00525890, (void*)&lab::MockU32<0x00525890>::fn);
    cm.sites({0x005174EA, 0x005174F5, 0x00517544, 0x00517573, 0x0051757F, 0x005175BA, 0x005175CF, 0x005175E5, 0x005175F0, 0x0051761F, 0x00517680, 0x005176C8, 0x005176FB,
              0x0051770F, 0x00517747, 0x00517765, 0x00517779, 0x005177A7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xF00];
    alignas(16) uint8_t objs[6][0x40];
    alignas(16) uint8_t sEq[0x40], sNe[0x40];
    alignas(16) uint8_t blk[0x70];
    lab::MockVT vtT, vtG;
    vtT.set(206, (void*)&lab::MockU32<206, uint32_t>::fn);
    vtT.set(306, (void*)&lab::MockU32<306>::fn);
    vtT.set(307, (void*)&lab::MockU32<307>::fn);
    vtT.set(308, (void*)&M308);
    vtT.set(310, (void*)&M310);
    vtT.set(311, (void*)&M311);
    vtG.set(177, (void*)&M177);
    vtG.set(196, (void*)&M196);
    vtG.set(203, (void*)&M203);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& o : objs) sc.add(o, sizeof o);
    sc.add(sEq, sizeof sEq);
    sc.add(sNe, sizeof sNe);
    sc.add(blk, sizeof blk);
    sys.declare(sc);
    for (int k = 0; k < 6; ++k) g_G[k] = objs[k];
    g_allocBlk = blk;
    static const uint32_t msgs[] = {0xC, 0xC, 0xD, 0xD, 0x10000009u, 0x1000000Au, 0x1000000Au, 0, 0xB, 0xE, 0x10000008u, 0x1000000Bu, 0xFFFFFFFFu, 0x0000000Cu | 0x100, 0x10000009u | 0x80000000u};
    for (int i = 0; i < 24000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& o : objs) lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, sEq, sizeof sEq);
        lab::fill(c.rng, sNe, sizeof sNe);
        lab::fill(c.rng, blk, sizeof blk);
        sys.fill(c.rng);
        memcpy(sEq, (const void*)(uintptr_t)0x0068CAFC, 0x16);                    // equal to the 22 bytes the original compares against
        memcpy(sNe, sEq, 0x16);
        sNe[c.rng.below(0x16)] ^= (uint8_t)(1u + c.rng.below(255));               // differs in exactly one byte, any position
        lab::putp(self, 0, vtT.slot);
        for (auto& o : objs) {
            lab::putp(o, 0, vtG.slot);
            const uint32_t k = c.rng.below(3);
            lab::putp(o, 4, k == 0 ? (void*)sEq : (k == 1 ? (void*)sNe : nullptr));
        }
        const uint32_t msg = c.rng.below(8) == 0 ? c.rng.u32() : msgs[c.rng.below(sizeof msgs / sizeof msgs[0])];
        g_al = c.rng.coin();
        g_vzero = c.rng.below(3) == 0;
        g_nullOK = ((msg == 0xCu) && !g_al);                                        // vf311 == 0 is only survivable on the 0xC path
        g_allocNull = c.rng.below(6) == 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, msg); }, [&] { return h2::impl::ZHITMAN2_vf241(self, nullptr, msg); });
    }
}
