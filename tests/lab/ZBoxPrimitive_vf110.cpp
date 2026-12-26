// Differential test: ZBoxPrimitive_vf110 (0x0044BEB0) against the original code. Lab v2: the five direct calls are mocked, vtable slot 46 is a vtable mock.
//   0x0047E340  __thiscall (this), 1 stack arg (a `ret 4` stub)              0x005C0150  __thiscall (stream), 2 stack args (ptr, count): writes a dword through ptr
//   0x005BF900  __thiscall (stream), no stack args
//   The stream mocks swap the object's vtable half of the time (the original reads the vtable pointer only AFTER the last stream call) and the 0x005C0150
//   mock writes scripted bytes through its pointer (so a wrong destination shows in the post-state).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoxPrimitive_vf110.cpp"

namespace {
void* g_vtB = nullptr;                                                 // the second vtable (slot 46 logs a different id)
uint8_t* g_self = nullptr;
uint32_t __fastcall ZBoxPrimitive_vf110_Read(void* stream, void*, uint32_t ptr, uint32_t n) {   // __thiscall, 2 stack args (RET 8)
    lab::rec(0x005C0150, stream, ptr, n);
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(ptr)), 0, lab::ret32());
    if (lab::ret32() & 1u) lab::putp(g_self, 0, g_vtB);
    return lab::ret32();
}
uint32_t __fastcall ZBoxPrimitive_vf110_Tail(void* stream, void*) {    // __thiscall, no stack args
    lab::rec(0x005BF900, stream);
    if (lab::ret32() & 1u) lab::putp(g_self, 0, g_vtB);
    return lab::ret32();
}
}

LAB_TEST(0x0044BEB0, 77, ZBoxPrimitive_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                   // RET 4; EAX = the vf46 result
    const Fn original = (Fn)0x0044BEB0;
    lab::MockVT vtA, vtB;
    vtA.set(46, (void*)&lab::MockU32<46, uint32_t>::fn);               // call [vtable+0xB8], 1 stack arg; random full EAX
    vtB.set(46, (void*)&lab::MockU32<0x1046, uint32_t>::fn);
    g_vtB = vtB.slot;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&lab::MockU32<0x0047E340, uint32_t>::fn);
    cm.mock(0x005C0150, (void*)&ZBoxPrimitive_vf110_Read);
    cm.mock(0x005BF900, (void*)&ZBoxPrimitive_vf110_Tail);
    cm.sites({0x0044BEB9, 0x0044BEC6, 0x0044BED3, 0x0044BEE0, 0x0044BEE7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60], stream[0x40];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vtA.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZBoxPrimitive_vf110(self, nullptr, stream); });
    }
}
