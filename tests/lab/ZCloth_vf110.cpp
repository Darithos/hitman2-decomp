// Differential test: ZCloth_vf110 (0x004364E0) + g_pSysInterface (SysIf fixture). Every callee is mocked:
//   0x47E340 (logs), the list class 0x5AE590 (ctor: records the list address in construction order), 0x5AE990 (count 0..4), 0x5AE180 (element i), 0x5AE5C0 (dtor:
//   scripted full EAX = the result), 0x5C08F0 (reads a list), the stream readers 0x5C0240 / 0x5C0460 / 0x5C0150 (log the target as an offset into `this` or as an offset
//   relative to the first-constructed list - i.e. the frame layout - and the count; write scripted dwords: [this+0x1C] / [this+0x18] get 0..8 incl. the clamp value 0),
//   0x5BF8E0 (peek: AL == 2 or not), 0x424330 / 0x424320 (log ECX = the engine and the reference), 0x4DFA10 (cdecl allocator: logs the size, returns a test block),
//   0x5BF900, and the slot-3 call on [[g]+0x18A0]+0x18 (NAKED: logs its ENTRY EAX = the vtable pointer the original preloads, returns the cloth data block P).
//   The list objects are logged by their construction index / frame offset (their addresses are stack addresses that differ between the two runs).
// Inputs: P's flag byte 0 / non-zero (the fix-up loop), small counts in P (the derived array pointers stay inside the block), [this+0x1C] 0..8.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCloth_vf110.cpp"

namespace z110 {
uint8_t* g_self = nullptr;
uint8_t* g_P = nullptr;
uint8_t* g_arr[3] = {};
uintptr_t g_list[3] = {};
int g_nList = 0, g_nAlloc = 0;
uint32_t id(const void* p) {
    const uintptr_t a = (uintptr_t)p;
    for (int k = 0; k < g_nList; ++k) if (g_list[k] == a) return 0x1000u + (uint32_t)k;
    return 0xBADu;
}
uint32_t where(const void* p) {
    const uintptr_t a = (uintptr_t)p, b = (uintptr_t)g_self;
    if (a >= b && a < b + 0x100) return (uint32_t)(a - b);
    return 0x10000u + (uint32_t)(a - g_list[0]);
}
uint32_t __fastcall MCtor(void* self, void*) {
    if (g_nList < 3) g_list[g_nList++] = (uintptr_t)self;
    lab::rec(0x005AE590, nullptr, where(self));
    return lab::ret32();
}
uint32_t __fastcall MDtor(void* self, void*) { lab::rec(0x005AE5C0, nullptr, id(self)); return lab::ret32(); }
uint32_t __fastcall MCount(void* self, void*) { lab::rec(0x005AE990, nullptr, id(self)); return lab::ret32() % 5; }
uint32_t __fastcall MElem(void* self, void*, uint32_t i) { lab::rec(0x005AE180, nullptr, id(self), i); return lab::ret32(); }
uint32_t __fastcall MRdList(void* self, void*, void* list) { lab::rec(0x005C08F0, self, id(list)); return lab::ret32(); }
uint32_t Fill(uint32_t* p, uint32_t n) {
    const uint32_t w = where(p);
    for (uint32_t k = 0; k < n; ++k) {
        const uint32_t r = lab::ret32();
        p[k] = (w == 0x1C || w == 0x18) ? r % 9 : ((r & 8) ? lab::ret32() : r % 6);
    }
    return lab::ret32();
}
uint32_t __fastcall MRd240(void* self, void*, uint32_t* p, uint32_t n) { lab::rec(0x005C0240, self, where(p), n); return Fill(p, n); }
uint32_t __fastcall MRd460(void* self, void*, uint32_t* p, uint32_t n) { lab::rec(0x005C0460, self, where(p), n); return Fill(p, n); }
uint32_t __fastcall MRd150(void* self, void*, uint32_t* p, uint32_t n) { lab::rec(0x005C0150, self, where(p), n); return Fill(p, n); }
uint32_t __fastcall MPeek(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | ((r & 0x300) ? 2u : (lab::ret32() & 0xFF));
}
uint32_t __cdecl MAlloc(uint32_t size) {
    lab::rec(0x004DFA10, nullptr, size);
    return (uint32_t)(uintptr_t)g_arr[(g_nAlloc++) % 3];
}
uint32_t __stdcall L3(uint32_t eax, void* self, uint32_t x) {
    lab::rec(3, self, eax, x);
    return (uint32_t)(uintptr_t)g_P;
}
__declspec(naked) void MSlot3() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call L3
        ret  4
    }
}
} // namespace z110

LAB_TEST(0x004364E0, 963, ZCloth_vf110) {
    using namespace z110;
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004364E0;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&lab::MockU32<0x0047E340, uint32_t>::fn);
    cm.mock(0x005AE590, (void*)&MCtor);
    cm.mock(0x005AE5C0, (void*)&MDtor);
    cm.mock(0x005AE990, (void*)&MCount);
    cm.mock(0x005AE180, (void*)&MElem);
    cm.mock(0x005C08F0, (void*)&MRdList);
    cm.mock(0x005C0240, (void*)&MRd240);
    cm.mock(0x005C0460, (void*)&MRd460);
    cm.mock(0x005C0150, (void*)&MRd150);
    cm.mock(0x005BF8E0, (void*)&MPeek);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x00424320, (void*)&lab::MockU32<0x00424320, uint32_t>::fn);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005BF900, (void*)&lab::MockU32<0x005BF900>::fn);
    cm.sites({0x00436509, 0x00436515, 0x0043652C, 0x0043653D, 0x00436552, 0x0043656C, 0x00436584, 0x00436591, 0x0043659E, 0x004365AB, 0x004365B8, 0x004365C7,
              0x004365D6, 0x004365E4, 0x004365F9, 0x0043660B, 0x00436618, 0x00436626, 0x00436637, 0x00436645, 0x00436729, 0x00436739, 0x00436758, 0x0043676A,
              0x00436784, 0x00436794, 0x004367B8, 0x004367C9, 0x004367E3, 0x004367FC, 0x0043681B, 0x0043682C, 0x00436847, 0x00436858, 0x0043686C, 0x00436883});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::SysIf sys;
    alignas(16) static uint8_t self[0x100], stream[0x20], s18a0[0x40], obj2[0x20], P[0x400], arr[3][0x40];
    g_self = self;
    g_P = P;
    for (int k = 0; k < 3; ++k) g_arr[k] = arr[k];
    lab::MockVT vObj2;
    vObj2.set(3, (void*)&MSlot3);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(s18a0, sizeof s18a0);
    sc.add(obj2, sizeof obj2);
    sc.add(P, sizeof P);
    for (auto& a : arr) sc.add(a, sizeof a);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, s18a0, sizeof s18a0);
        lab::fill(c.rng, obj2, sizeof obj2);
        lab::fill(c.rng, P, sizeof P);
        for (auto& a : arr) lab::fill(c.rng, a, sizeof a);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x18A0, s18a0);
        lab::putp(s18a0, 0x18, obj2);
        lab::putp(obj2, 0, vObj2.slot);
        P[0] = c.rng.coin() ? 0 : (uint8_t)(c.rng.u32() | 1);
        for (int k = 8; k <= 0x18; k += 4) lab::put32(P, k, c.rng.below(5));
        lab::Both(c, sc, c.rng.u32(), [&] { g_nList = 0; g_nAlloc = 0; return original(self, stream); },
                  [&] { g_nList = 0; g_nAlloc = 0; return h2::impl::ZCloth_vf110(self, nullptr, stream); });
    }
}
