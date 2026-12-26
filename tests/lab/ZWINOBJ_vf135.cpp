// Differential test: ZWINOBJ_vf135 (0x004B9AC0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) whose +0x18A0 points at a holder block whose +0x18 is the allocator
// object (only the ECX of the three allocation calls). Lab v2 call mocks:
//   0x0042BDE0 (__thiscall(stream, &dst), RET 4)  stores a SMALL scripted count (0 in one case of eight, else 1..5) through the pointer (this+0x34 / this+0x38), so the loops stay short;
//   0x00614AB0 / 0x00614AF0 / 0x00614AD0 (__thiscall allocators, 1 arg)  return one of three 0x100-byte blocks (never null: the original dereferences the result unchecked).
// Virtual methods: stream slot 6 (NAKED, 2 args (ptr, byte count), RET 8) writes scripted bytes into the destination (the records the function relocates) and, like real callees may, sometimes
// returns WITHOUT writing EAX; slot 131 of this (NAKED, no args) likewise. The full EAX is compared: on the empty path the entry EAX of slot 131 is 0, on the other it is the EAX of the LAST slot-6
// call (itself either r3, the third allocation, or a random value).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINOBJ_vf135.cpp"

namespace {
typedef uint32_t U;
lab::Scene* g_sc = nullptr;
lab::SysIf* g_sys2 = nullptr;
// The allocator mocks may re-point g_pSysInterface at a SECOND sysinterface (half of the time): the function re-reads it before each allocation (reset to the first one every case).
void maybeRepoint() { if (lab::ret32() & 1) g_sc->globalPtr(0x006A8C64, g_sys2->blk, 0); }
template <unsigned ADDR> void* __fastcall MAlloc(void* self, void*, U n) {
    lab::rec(ADDR, self, n);
    maybeRepoint();
    return lab::retPtr();
}

uint32_t __fastcall M42BDE0(void* stream, void*, uint32_t* dst) {
    lab::rec(0x0042BDE0, stream, dst);
    const U r = lab::ret32();
    *dst = (r & 7) == 0 ? 0u : ((r >> 3) % 5) + 1;
    return lab::ret32();
}
uint8_t* g_self = nullptr;
uint32_t __cdecl H6(void* ecxv, U eaxIn, U id, uint8_t* p, U n) {
    lab::rec(id, ecxv, p, n);
    for (U i = 0; i < n && i < 64; ++i) p[i] = static_cast<uint8_t>(lab::ret32());
    if (n == 8) {                                                  // a loop-body read: the function must re-read this+0x38, +0x40 and +0x30 afterwards (the stream may have changed them)
        const U z = lab::ret32();
        if ((z & 3) == 0) lab::put32(g_self, 0x38, (z >> 8) % 6);
        if ((z & 0x30) == 0) lab::putp(g_self, 0x40, lab::retPtr());
        if ((z & 0x300) == 0) lab::put32(g_self, 0x30, lab::ret32());
    }
    const U r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M6() {                                      // __thiscall, 2 stack args, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push 6
        push eax
        push ecx
        call H6
        add  esp, 20
        ret  8
    }
}
uint32_t __cdecl H131(void* ecxv, U eaxIn, U id) {
    lab::rec(id, ecxv);
    const U r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M131() {                                    // __thiscall, no stack args, plain RET
    __asm {
        push 131
        push eax
        push ecx
        call H131
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x004B9AC0, 246, ZWINOBJ_vf135) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B9AC0;
    lab::MockVT svt, ovt;
    svt.set(6, (void*)&M6);
    ovt.set(131, (void*)&M131);
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x00614AB0, (void*)&MAlloc<0x00614AB0>);
    cm.mock(0x00614AF0, (void*)&MAlloc<0x00614AF0>);
    cm.mock(0x00614AD0, (void*)&MAlloc<0x00614AD0>);
    cm.sites({0x004B9AD0, 0x004B9AF1, 0x004B9B11, 0x004B9B28, 0x004B9B7C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100], stream[0x40], holder[0x40], alloc[0x40], holder2[0x40], alloc2[0x40], blk[3][0x100];
    lab::g_retPtrs = {blk[0], blk[1], blk[2]};
    g_self = self;
    lab::SysIf sys, sys2;
    lab::Scene sc;
    g_sc = &sc;
    g_sys2 = &sys2;
    sc.add(holder2, sizeof holder2);
    sc.add(alloc2, sizeof alloc2);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(holder, sizeof holder);
    sc.add(alloc, sizeof alloc);
    for (auto& b : blk) sc.add(b, sizeof b);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, alloc, sizeof alloc);
        for (auto& b : blk) lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, holder2, sizeof holder2);
        lab::fill(c.rng, alloc2, sizeof alloc2);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                        // reset: a mock of the previous case may have re-pointed it
        lab::putp(self, 0, ovt.slot);
        lab::putp(stream, 0, svt.slot);
        lab::putp(holder, 0x18, alloc);
        lab::putp(sys.blk, 0x18A0, holder);
        lab::putp(holder2, 0x18, alloc2);
        lab::putp(sys2.blk, 0x18A0, holder2);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWINOBJ_vf135(self, nullptr, stream); });
    }
    lab::g_retPtrs.clear();
}
