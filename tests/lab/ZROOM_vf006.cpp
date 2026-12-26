// Differential test: ZROOM_vf006 (0x0044EC80) against the original code. Direct calls mocked (callmock.h):
//  * 0x0043F130 (base loader, thiscall, 1 arg): returns a random EAX whose low byte is zero a quarter of the time (the real callee always ends with AL = 1, so that branch is driven by the
//    mock only; the original returns the callee's FULL EAX on it, which is compared);
//  * 0x0042BDE0 (stream read, thiscall on the stream, 1 pointer arg, RET 4): logs `this` and the pointer (a pointer into the stack = the original's incoming-argument slot is logged as a
//    marker, because the frames of the two versions differ), writes a scripted dword through it (zero a third of the time: that is the value the function tests) and returns a random
//    full EAX (the real one returns its `this`; the function's EAX takes bits 8..31 from the LAST call);
//  * 0x004DFA10 (allocator, cdecl, 1 arg; zero about half of the time), 0x005ADE50 (sub-object ctor, thiscall, 2 stack args; random EAX: the RESULT is stored);
//  * the stream's virtual slot 10 (+0x28, one stack arg).
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZROOM_vf006.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
uint32_t __fastcall M43F130(void* self, void*, uint32_t a1) {
    lab::rec(0x0043F130, self, a1);
    uint32_t r = lab::ret32();
    if ((r & 3) == 0) r &= 0xFFFFFF00u;
    return r;
}
uint32_t __fastcall M42BDE0(void* self, void*, void* ptr) {
    lab::g_env.log.push_back(lab::u32Of(self));
    lab::g_env.log.push_back(onStack(ptr) ? 0x57AC0001u : lab::u32Of(ptr));
    uint32_t v = lab::ret32();
    if ((v % 3) == 0) v = 0;
    memcpy(ptr, &v, 4);
    return lab::ret32();
}
uint32_t __cdecl MAlloc(uint32_t size) {
    lab::rec(0x004DFA10u, nullptr, size);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
} // namespace

LAB_TEST(0x0044EC80, 219, ZROOM_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0044EC80;
    lab::CallMocks cm;
    cm.mock(0x0043F130, (void*)&M43F130);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.sites({0x0044EC9F, 0x0044ECC4, 0x0044ECD2, 0x0044ECE0, 0x0044ECEC, 0x0044ECFB, 0x0044ED19, 0x0044ED41});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vt;
    vt.set(10, (void*)&lab::MockU32<10, uint32_t>::fn);
    alignas(16) uint8_t obj[2][0x100];                          // the room (a second block is a guard)
    alignas(16) uint8_t strm[0x20];                             // the stream object: only its vtable is used
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(strm, sizeof strm);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, strm, sizeof strm);
        lab::putp(strm, 0, vt.slot);
        void* const self = obj[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::ZROOM_vf006(self, nullptr, strm); });
    }
}
