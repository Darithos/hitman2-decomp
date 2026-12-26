// Differential test: ZEngineDataBase_LoadBoundTrees (0x0041FFF0) against the original code. Global fixture: 0x006A8C58 (the allocator object: a Scene::globalPtr to a mock block with a mock
// vtable; slot 17 (+0x44, one stack arg) is a naked mock that sometimes returns its ENTRY EAX unchanged (the vtable pointer): the original then keeps the vtable pointer as the mark and returns it,
// which only a reimplementation that preloads EAX like the original reproduces). Direct calls mocked: 0x0041D590 (GetTreesSize: 0, 0xFFFFFFFF or a random size), 0x004DFA10 (__cdecl alloc),
// 0x0041D620 (GetTreesData, 2 stack args, RET 8). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_LoadBoundTrees.cpp"

namespace {
uint32_t __fastcall M41D590(void* ecxv, void*) {
    lab::rec(0x0041D590, ecxv);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r & 3) == 1 ? 0xFFFFFFFFu : (r | 1u);
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return lab::ret32();
}
uint32_t __cdecl HAlloc(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a1) {
    lab::rec(id, ecxv, a1);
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

LAB_TEST(0x0041FFF0, 128, ZEngineDataBase_LoadBoundTrees) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041FFF0;
    lab::CallMocks cm;
    cm.mock(0x0041D590, (void*)&M41D590);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x0041D620, (void*)&lab::MockU32<0x0041D620, uint32_t, uint32_t>::fn);
    cm.sites({0x00420012, 0x00420044, 0x0042005C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB00], allocObj[0x40];
    lab::MockVT vtAlloc;
    vtAlloc.set(17, (void*)&MAlloc17);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C58, allocObj, sizeof allocObj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, allocObj, sizeof allocObj);
        lab::putp(allocObj, 0, vtAlloc.slot);
        lab::put32(self, 0xAE4, c.rng.coin() ? 0u : c.rng.u32());
        lab::put32(self, 0xAE8, c.rng.coin() ? 0u : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_LoadBoundTrees(self, nullptr); });
    }
}
