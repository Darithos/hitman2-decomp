// Differential test: ZCTRLIKLNKOBJ_vf005 (0x0046F770) against the original code. Lab v2 mocks (tests/lab/callmock.h):
//   0x004701D0  __thiscall(this, stream) RET 4: a NAKED pass-through mock that, like the real base save (whose early exit comes from a nested call and whose success exits only write AL),
//               sometimes returns WITHOUT writing EAX (then EAX is the entry EAX of the whole function: the original is called through lab::EaxThunk with a random K that is passed to the
//               reimplementation as entryEax), sometimes writes only AL, sometimes writes all of EAX; AL == 0 (failure) and AL != 0 (success) both occur;
//   stream slot 4 (vf4(this + 0x1F9, 4))  logs the 4 bytes at the pointer, then RE-WRITES this->0x1FD / 0x201;
//   0x0042BDC0  __thiscall(stream, int) RET 4: logs the stream and the value, re-writes this->0x201 (the second dword is read AFTER the first call), returns a random full EAX
//               (the real one returns the stream pointer in full: the result's upper bytes reach EAX through `mov al,1`).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZCTRLIKLNKOBJ_vf005.cpp"

namespace {
uint8_t* g_self = nullptr;                                          // the ZCTRLIKLNKOBJ of this run (the mocks poke at it)

uint32_t __cdecl H4701D0(void* self, uint32_t stream, uint32_t eaxIn) {
    lab::rec(0x004701D0, self, stream);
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
__declspec(naked) void M4701D0() {          // __thiscall(this=ecx, stream), RET 4: calls H4701D0(ecx, stream, eax) and returns its result
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call H4701D0
        add  esp, 12
        ret  4
    }
}
void __fastcall MSlot4(void* stream, void*, uint8_t* p, uint32_t n) {   // RET 8
    lab::rec(4, stream, p, n);
    for (uint32_t k = 0; k < n && k < 8; ++k) lab::g_env.log.push_back(p[k]);   // the bytes the caller asks to write
    lab::put32(g_self, 0x1FD, lab::ret32());                        // read AFTER this call
    lab::put32(g_self, 0x201, lab::ret32());
}
uint32_t __fastcall M42BDC0(void* stream, void*, uint32_t v) {      // RET 4
    lab::rec(0x0042BDC0, stream, v);
    lab::put32(g_self, 0x201, lab::ret32());                        // the third field is read AFTER the first call
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0046F770, 74, ZCTRLIKLNKOBJ_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                // RET 4
    lab::EaxThunk th(0x0046F770);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004701D0, (void*)&M4701D0);
    cm.mock(0x0042BDC0, (void*)&M42BDC0);
    cm.sites({0x0046F779, 0x0046F7A0, 0x0046F7AE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(4, (void*)&MSlot4);
    alignas(16) uint8_t self[0x210];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    g_self = self;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        const uint32_t k = ((i & 3) == 0) ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32();   // the caller's EAX; AL == 0 a quarter of the time
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZCTRLIKLNKOBJ_vf005(self, k, stream); });
    }
    g_self = nullptr;
}
