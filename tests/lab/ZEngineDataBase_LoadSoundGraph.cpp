// Differential test: ZEngineDataBase_LoadSoundGraph (0x004200A0) against the original code. Global fixtures: 0x006A8C64 (g_pSysInterface, lab::SysIf; the sound object is a mock block at sys+0x189C,
// null 1/4 of the time, vtable slot 36 (+0x90, 2 stack args) mocked) and 0x006A8C58 (the allocator object: a Scene::globalPtr to a mock block; slot 17 (+0x44, one stack arg) is a naked mock that
// sometimes returns its ENTRY EAX unchanged: the original calls it with EAX = the SYSTEM POINTER the first time and the allocator's vtable pointer the second time, and keeps / returns the
// result, so only a reimplementation that preloads EAX like the original reproduces it). Direct calls mocked: 0x0041E1F0 (GetSoundGraphSize: 0, negative or positive), 0x004DFA10 (__cdecl alloc),
// 0x0041E280 (GetSoundGraphData, 2 stack args, RET 8). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_LoadSoundGraph.cpp"

namespace {
uint32_t __fastcall M41E1F0(void* ecxv, void*) {
    lab::rec(0x0041E1F0, ecxv);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r & 3) == 1 ? (r | 0x80000000u) : ((r & 0x7FFFFFFFu) | 1u);
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return lab::ret32();
}
uint32_t __cdecl HAlloc(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a1) {
    lab::rec(id, ecxv, eaxIn, a1);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void MAlloc17() { __asm { push dword ptr [esp + 4]
                                            push 17
                                            push eax
                                            push ecx
                                            call HAlloc
                                            add  esp, 16
                                            ret  4 } }
} // namespace

LAB_TEST(0x004200A0, 110, ZEngineDataBase_LoadSoundGraph) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004200A0;
    lab::CallMocks cm;
    cm.mock(0x0041E1F0, (void*)&M41E1F0);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x0041E280, (void*)&lab::MockU32<0x0041E280, uint32_t, uint32_t>::fn);
    cm.sites({0x004200C8, 0x004200D5, 0x004200E3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], allocObj[0x40], sndObj[0x40];
    lab::MockVT vtAlloc, vtSnd;
    vtAlloc.set(17, (void*)&MAlloc17);
    vtSnd.set(36, (void*)&lab::MockU32<36, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sndObj, sizeof sndObj);
    sys.declare(sc);
    sc.globalPtr(0x006A8C58, allocObj, sizeof allocObj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, allocObj, sizeof allocObj);
        lab::fill(c.rng, sndObj, sizeof sndObj);
        sys.fill(c.rng);
        lab::putp(allocObj, 0, vtAlloc.slot);
        lab::putp(sndObj, 0, vtSnd.slot);
        lab::putp(sys.blk, 0x189C, c.rng.below(4) ? (void*)sndObj : nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_LoadSoundGraph(self, nullptr); });
    }
}
