// Differential test: ZOnScreenDisplay_vf006 (0x00561B60) against the original code. Lab v2: every direct callee is mocked (tests/lab/callmock.h):
//  * 0x0043BC30 (base load, __thiscall(this, stream), RET 4): returns a random full EAX whose AL is 0 about a quarter of the time (the original's early `ret` path returns that EAX
//    unchanged, in full) and non-zero otherwise (the rest of the load runs);
//  * 0x00561DF0 (re-bind, __thiscall, no args): logs `this`;
//  * 0x0042BE20 (stream->ReadByte(ptr), RET 4) / 0x0042BDE0 (ReadDword(ptr)) / 0x0042C0E0 (ReadHandle(ptr)): log (stream, ptr) -- ptr = this+OFF with the same `this` on both sides,
//    so every destination offset and the CALL ORDER are compared -- and write scripted data of the right size (1 / 4 / 4 bytes) there; they return a random FULL EAX (the real
//    callees return their ECX); the original ends `mov al,1` after the last call, so EAX = (that result & 0xFFFFFF00) | 1: compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZOnScreenDisplay_vf006.cpp"

namespace {
uint32_t __fastcall M43BC30(void* self, void*, void* stream) {
    lab::rec(0x0043BC30, self, stream);
    uint32_t r = lab::ret32();
    const uint32_t sel = lab::ret32();
    if ((sel & 3) == 0) r &= 0xFFFFFF00u;                                    // AL = 0 -> early return
    else if ((r & 0xFFu) == 0) r |= 1u + ((sel >> 8) & 0x7Fu);              // AL != 0 -> the load continues
    return r;
}
uint32_t __fastcall M561DF0(void* self, void*) {
    lab::rec(0x00561DF0, self);
    return lab::ret32();
}
uint32_t __fastcall MReadByte(void* stream, void*, uint8_t* p) {
    lab::rec(0x0042BE20, stream, p);
    *p = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall MReadDword(void* stream, void*, uint8_t* p) {
    lab::rec(0x0042BDE0, stream, p);
    lab::put32(p, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall MReadHandle(void* stream, void*, uint8_t* p) {
    lab::rec(0x0042C0E0, stream, p);
    lab::put32(p, 0, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00561B60, 275, ZOnScreenDisplay_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00561B60;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&M43BC30);
    cm.mock(0x00561DF0, (void*)&M561DF0);
    cm.mock(0x0042BE20, (void*)&MReadByte);
    cm.mock(0x0042BDE0, (void*)&MReadDword);
    cm.mock(0x0042C0E0, (void*)&MReadHandle);
    cm.sites({0x00561B69, 0x00561B79, 0x00561B87, 0x00561B95, 0x00561BA3, 0x00561BB1, 0x00561BBF, 0x00561BCD, 0x00561BDB, 0x00561BE9, 0x00561BF7, 0x00561C05, 0x00561C13,
              0x00561C21, 0x00561C2F, 0x00561C3D, 0x00561C4B, 0x00561C59, 0x00561C67});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x700];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZOnScreenDisplay_vf006(self, nullptr, stream); });
    }
}
