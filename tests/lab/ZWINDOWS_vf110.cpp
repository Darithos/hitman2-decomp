// Differential test: ZWINDOWS_vf110 (0x004BCAE0) against the original code. Lab v2 + global fixture lab::SysIf (0x006A8C64; its +0x98 object is the ECX of the 0x00424330 calls).
//  * 0x0042F6C0 (base handler, __thiscall RET 4), 0x00424330 (GeomRefToPtr, __thiscall 1 arg) are mocked (logs + scripted full EAX);
//  * 0x005C0240 / 0x005C0460 (stream reader: stream, int* dest, count) write ONE scripted dword through `dest`; the destinations are stack slots in the original (the reused argument slot and the frame
//    slots), so the mock logs the pointer only when it lies inside `this` (this+0x6C) and the scripted VALUES show up as the arguments of the later 0x00424330 calls / the stored flags;
//    values are zero / non-zero on purpose (the flags are `!= 0`);
//  * 0x005BF8E0 returns the chunk type in AL (3 about half of the time) with random upper bits; 0x005BF900 is a naked pass-through that, like the real callee, sometimes returns WITHOUT writing EAX
//    (EAX = (entry EAX & 0xFFFFFF00) | 0xFF): its entry EAX is the 0x005BF8E0 result (type != 3) or the value read by the last 0x005C0460 (type == 3), so the full-EAX compare proves the preload thunk;
//  * this->vf196 (call [vt+0x310], 1 stack arg) is a vtable mock on `this`; the global pointer is re-pointed by the first 0x00424330 call sometimes (the original reads it again before the second one).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf110.cpp"

namespace {
uint8_t* g_self = nullptr;
lab::Scene* g_sc = nullptr;
lab::SysIf* g_sys2 = nullptr;

uint32_t Val() {                                                        // a scripted dword: often zero, else random
    const uint32_t r = lab::ret32();
    return (r & 3u) == 0u ? 0u : lab::ret32();
}
template <uint32_t ADDR> uint32_t __fastcall Reader(void* stream, void*, uint32_t dest, uint32_t count) {
    const bool inSelf = dest >= reinterpret_cast<uintptr_t>(g_self) && dest < reinterpret_cast<uintptr_t>(g_self) + 0x640;
    lab::rec(ADDR, stream, inSelf ? dest : 0u, count);
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(dest)), 0, Val());
    return lab::ret32();
}
uint32_t __fastcall M424330(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00424330, ecxv, a);
    if ((lab::ret32() & 3u) == 0u) g_sc->setG<uint32_t>(0x006A8C64, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_sys2->blk)));
    return lab::ret32();
}
uint32_t __fastcall M5BF8E0(void* stream, void*) {
    lab::rec(0x005BF8E0, stream);
    const uint32_t r = lab::ret32();
    uint32_t al = (r >> 8) & 0xFFu;
    if (r & 1u) al = 3u;
    else if (al == 3u) al = 4u;
    return (r & 0xFFFF0000u) | ((r * 0x9E3779B1u) & 0xFF00u) | al;
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1u) return (eaxIn & 0xFFFFFF00u) | 0xFFu;
    return lab::ret32();
}
__declspec(naked) void M5BF900() { __asm { push eax
                                          push ecx
                                          call H5BF900
                                          add  esp, 8
                                          ret } }
} // namespace

LAB_TEST(0x004BCAE0, 212, ZWINDOWS_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004BCAE0;
    lab::MockVT selfVt;
    selfVt.set(196, (void*)&lab::MockU32<196, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x0042F6C0, (void*)&lab::MockU32<0x0042F6C0, uint32_t>::fn);
    cm.mock(0x005C0240, (void*)&Reader<0x005C0240>);
    cm.mock(0x005C0460, (void*)&Reader<0x005C0460>);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x004BCAEC, 0x004BCAFA, 0x004BCB10, 0x004BCB2B, 0x004BCB39, 0x004BCB4E, 0x004BCB62, 0x004BCB7F, 0x004BCB91, 0x004BCBA7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x640];
    alignas(16) uint8_t stream[0x40];
    g_self = self;
    lab::SysIf sys, sys2;
    g_sys2 = &sys2;
    lab::Scene sc;
    g_sc = &sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                                          // undo a re-pointing of the previous case
        lab::putp(self, 0, selfVt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWINDOWS_vf110(self, nullptr, stream); });
    }
    g_sc = nullptr;
}
