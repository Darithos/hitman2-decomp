// Differential test: ZScrollArea_vf110 (0x004C2040) against the original code. Lab v2: all direct callees are mocked:
//   0x004BEFD0 (__thiscall, one stack arg) base read, result ignored
//   0x005C0460 / 0x005C0240 (__thiscall on the stream, (int* dest, count), RET 8): the stream reader. The mock logs the stream and the count (the dest is the function's own argument slot
//       or its own 4-byte local: stack addresses, not comparable), then writes a scripted int into dest: 0, a random value, a small value, or NOTHING (the real reader leaves dest alone when
//       the record has the wrong type; then the original's slot still holds the stream pointer, and the local still holds `this`)
//   0x0040D7D0 (__thiscall, ecx = handle, plain RET): returns a random full EAX (the "object" stored at +0xA4 and the EAX the original has when it calls 0x005BF900)
//   0x005BF900 (__thiscall, no stack arg): NAKED EAX PASS-THROUGH mock that, like the real callee, sometimes returns WITHOUT writing the upper 24 bits of EAX (returns its entry EAX,
//       or only AL changed), sometimes a full random EAX. The original's entry EAX is the 0x0040D7D0 result, so the full-EAX comparison fails unless the reimplementation preloads it.
// The two ints become floats (FILD / FSTP) at +0xB0 / +0xB4, compared bit for bit through the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollArea_vf110.cpp"

namespace {
uint8_t* g_blk = nullptr;                                                      // the scroll area under test: its fields are logged at every callee call (the stores +0xB0 / +0xB4 / +0xA4 must happen between the calls, in order)
void logFields() {
    lab::g_env.log.push_back(lab::get32(g_blk, 0xB0));
    lab::g_env.log.push_back(lab::get32(g_blk, 0xB4));
    lab::g_env.log.push_back(lab::get32(g_blk, 0xA4));
}
uint32_t __fastcall M40D7D0(void* self, void*) {
    lab::rec(0x0040D7D0, self);
    logFields();
    return lab::ret32();
}
uint32_t __fastcall M4BEFD0(void* self, void*, void* stream) {
    lab::rec(0x004BEFD0, self, stream);
    logFields();
    return lab::ret32();
}
template <uint32_t SLOT> uint32_t __fastcall MockRead(void* self, void*, void* dest, uint32_t count) {
    lab::rec(SLOT, self, count);
    logFields();
    int32_t* d = static_cast<int32_t*>(dest);
    switch (lab::ret32() & 3) {
        case 0: *d = 0; break;
        case 1: *d = static_cast<int32_t>(lab::ret32()); break;
        case 2: break;                                                         // wrote nothing
        default: *d = static_cast<int32_t>(lab::ret32() & 7); break;
    }
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    logFields();
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M5BF900() {          // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004C2040, 105, ZScrollArea_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C2040;
    lab::CallMocks cm;
    cm.mock(0x004BEFD0, (void*)&M4BEFD0);
    cm.mock(0x005C0460, (void*)&MockRead<0x005C0460>);
    cm.mock(0x005C0240, (void*)&MockRead<0x005C0240>);
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x004C204A, 0x004C2058, 0x004C2070, 0x004C2088, 0x004C2091, 0x004C209E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0];
    g_blk = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const stream = (c.rng.below(4) == 0) ? nullptr : reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));   // never dereferenced (all readers are mocks)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZScrollArea_vf110(self, nullptr, stream); });
    }
    g_blk = nullptr;
}
