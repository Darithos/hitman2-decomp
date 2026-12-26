// Differential test: ZCTRLIKLNKOBJ_vf006 (0x0046F7C0) against the original code. Lab v2 mocks (tests/lab/callmock.h):
//   0x00470310  __thiscall(this, stream) RET 4: a NAKED pass-through mock that, like the real base load (whose early exit comes from a nested call and whose success exit only writes AL),
//               sometimes returns WITHOUT writing EAX (then EAX is the entry EAX of the whole function: the original is called through lab::EaxThunk with a random K that is passed to the
//               reimplementation as entryEax), sometimes writes only AL, sometimes writes all of EAX; AL == 0 (failure) and AL != 0 (success) both occur;
//   stream slot 6 (vf6(this + 0x1F9, 4))  logs the pointer and count, writes scripted bytes into the 4 bytes at this+0x1F9;
//   0x0042BDE0  __thiscall(stream, int* dest) RET 4: logs the stream and the destination pointer (this+0x1FD, then this+0x201), writes a scripted dword through it, returns a random full EAX
//               (the real one returns the stream pointer in full: the result's upper bytes reach EAX through `mov al,1`).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZCTRLIKLNKOBJ_vf006.cpp"

namespace {
uint32_t __cdecl H470310(void* self, uint32_t stream, uint32_t eaxIn) {
    lab::rec(0x00470310, self, stream);
    lab::g_env.log.push_back(eaxIn);                                // the EAX the caller has at this call (= the entry EAX)
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: return eaxIn;                                       // never writes EAX
        case 1: return eaxIn & 0xFFFFFF00u;                         // only AL written, zero
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + ((r >> 8) % 255u));   // only AL written, non-zero
        case 3: return lab::ret32() & 0xFFFFFF00u;                  // all of EAX written, AL == 0
        case 4: return lab::ret32() | 0x10u;                        // all of EAX written, AL != 0
        default: return lab::ret32();
    }
}
__declspec(naked) void M470310() {          // __thiscall(this=ecx, stream), RET 4: calls H470310(ecx, stream, eax) and returns its result
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call H470310
        add  esp, 12
        ret  4
    }
}
void __fastcall MSlot6(void* stream, void*, uint8_t* p, uint32_t n) {   // RET 8
    lab::rec(6, stream, p, n);
    lab::put32(p, 0, lab::ret32());                                 // the 4 bytes read into this+0x1F9 (unaligned)
}
uint32_t __fastcall M42BDE0(void* stream, void*, uint8_t* dest) {   // RET 4
    lab::rec(0x0042BDE0, stream, dest);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0046F7C0, 74, ZCTRLIKLNKOBJ_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                // RET 4
    lab::EaxThunk th(0x0046F7C0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00470310, (void*)&M470310);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.sites({0x0046F7C9, 0x0046F7F0, 0x0046F7FE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(6, (void*)&MSlot6);
    alignas(16) uint8_t self[0x210];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        const uint32_t k = ((i & 3) == 0) ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32();   // the caller's EAX; AL == 0 a quarter of the time
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZCTRLIKLNKOBJ_vf006(self, k, stream); });
    }
}
