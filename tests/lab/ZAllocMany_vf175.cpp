// Differential test: ZAllocMany_vf175 (0x00422540) against the original code. Lab v2 + globals 0x006A8C64 (SysIf fixture) and 0x006A8C58 (allocator-like object pointer, own block).
//   Stream mock: slot 6 writes 4 scripted bytes (zero about 1/4 of the time). Unknown-class virtual callees (vf12, vf7, sub vf2 / vf1 / vf0, the g[+8] function) are NAKED mocks that either hand
//   back their entry EAX unchanged (like a callee that never writes EAX), return 0 or a random value; the preloaded EAX of the original is therefore part of the compared result.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZAllocMany_vf175.cpp"

namespace {
uint32_t __cdecl Pick(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return 0;
        default: return r | 0x100u;
    }
}
uint32_t __cdecl H0(uint32_t id, uint32_t eaxIn, void* ecxIn) { lab::rec(id, ecxIn, eaxIn); return Pick(eaxIn); }
uint32_t __cdecl H1(uint32_t id, uint32_t eaxIn, void* ecxIn, uint32_t a1) { lab::rec(id, ecxIn, eaxIn, a1); return Pick(eaxIn); }
uint32_t __cdecl H2(uint32_t id, uint32_t eaxIn, void* ecxIn, uint32_t a1, uint32_t a2) { lab::rec(id, ecxIn, eaxIn, a1, a2); return Pick(eaxIn); }
__declspec(naked) void N_sub2() { __asm { push ecx
                                          push eax
                                          push 0x1002
                                          call H0
                                          add esp, 12
                                          ret } }
__declspec(naked) void N_fn() { __asm { push ecx
                                        push eax
                                        push 0x10F0
                                        call H0
                                        add esp, 12
                                        ret } }
__declspec(naked) void N_vf12() { __asm { push dword ptr [esp + 4]
                                          push ecx
                                          push eax
                                          push 12
                                          call H1
                                          add esp, 16
                                          ret 4 } }
__declspec(naked) void N_vf7() { __asm { push dword ptr [esp + 4]
                                         push ecx
                                         push eax
                                         push 7
                                         call H1
                                         add esp, 16
                                         ret 4 } }
__declspec(naked) void N_sub1() { __asm { push dword ptr [esp + 4]
                                          push ecx
                                          push eax
                                          push 0x1001
                                          call H1
                                          add esp, 16
                                          ret 4 } }
__declspec(naked) void N_sub0() { __asm { push dword ptr [esp + 8]
                                          push dword ptr [esp + 8]
                                          push ecx
                                          push eax
                                          push 0x1000
                                          call H2
                                          add esp, 20
                                          ret 8 } }
uint32_t g_arena = 0;
uint32_t __fastcall M6(void* self, void*, uint32_t dest, uint32_t n) {
    lab::rec(6, self, (dest - g_arena < 0x140u) ? dest : 0xFFFFFFFFu, n);   // stack slots differ between the two runs: log only block addresses
    uint32_t v = lab::ret32();
    if ((v & 3) == 0) v = 0;
    else if ((v & 7) == 1) v |= 8u;
    memcpy((void*)(uintptr_t)dest, &v, 4);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00422540, 465, ZAllocMany_vf175) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00422540;
    static lab::MockVT streamVt, selfVt, subVt, avt, vtY;
    streamVt.set(6, (void*)&M6);
    selfVt.set(22, (void*)&lab::MockU32<22, uint32_t>::fn);
    selfVt.set(23, (void*)&lab::MockU32<23, uint32_t, uint32_t>::fn);
    subVt.set(2, (void*)&N_sub2);
    subVt.set(1, (void*)&N_sub1);
    subVt.set(0, (void*)&N_sub0);
    avt.set(45, (void*)&lab::MockU32<45, uint32_t>::fn);
    avt.set(7, (void*)&N_vf7);
    avt.set(41, (void*)&lab::MockU32<41, uint32_t>::fn);
    vtY.set(12, (void*)&N_vf12);
    lab::CallMocks cm;
    cm.mock(0x005C09F0, (void*)&lab::MockU32<0x005C09F0, uint32_t>::fn);
    cm.sites({0x0042261A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t arena[0x140];
    uint8_t* const self = arena + 16;
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t objX[0x40], objY[0x40], alloc[0x40];
    static lab::SysIf sys;
    g_arena = (uint32_t)(uintptr_t)arena;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(stream, sizeof stream);
    sc.add(objX, sizeof objX);
    sc.add(objY, sizeof objY);
    sys.declare(sc);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, objX, sizeof objX);
        lab::fill(c.rng, objY, sizeof objY);
        lab::fill(c.rng, alloc, sizeof alloc);
        sys.fill(c.rng);
        lab::putp(stream, 0, streamVt.slot);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(objY, 0, vtY.slot);
        lab::putp(alloc, 0, avt.slot);
        lab::putp(sys.engine, 0xC8, subVt.slot);
        // chain engine+4 -> objX, objX+4 -> objY (null at either level about 1/8 of the time)
        lab::putp(sys.engine, 4, (c.rng.below(8) == 0) ? nullptr : (void*)objX);
        lab::putp(objX, 4, (c.rng.below(8) == 0) ? nullptr : (void*)objY);
        const uint32_t me = (uint32_t)(uintptr_t)self;
        const uint32_t lo = me - c.rng.below(2) * 16 + c.rng.below(2);
        const uint32_t hi = me + 16 - c.rng.below(2) * 20;
        lab::put32(alloc, 0xC, lo);
        lab::put32(alloc, 0x10, hi);
        lab::put32(alloc, 8, (c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)&N_fn);
        if (c.rng.below(2) == 0) lab::put32(self, (size_t)-4, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZAllocMany_vf175(self, nullptr, stream); });
    }
}
