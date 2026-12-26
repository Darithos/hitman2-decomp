// Differential test: ZOnScreenDisplay_vf005 (0x00561C80) against the original code. Lab v2: every direct callee is mocked (tests/lab/callmock.h):
//  * 0x0043BBF0 (base save, __thiscall(this, stream), RET 4): returns a random full EAX whose AL is 0 about a quarter of the time (the original's early `ret` path returns that EAX
//    unchanged, in full) and non-zero otherwise (the rest of the save runs);
//  * 0x0042BE00 (stream->WriteByte(value), RET 4) / 0x0042BDC0 (WriteDword(value)) / 0x0042C0B0 (WriteHandle(value)): log (stream, value) -- the byte values are logged as the full
//    pushed dword, so a missing zero-extension shows up, and each mock MODIFIES several fields of the object (so a field read too early -- before the previous callee ran -- shows up)
//    -- and return a random FULL EAX (the real callees return their ECX); the original ends `mov al,1` after the last call, so EAX = (that result & 0xFFFFFF00) | 1: compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZOnScreenDisplay_vf005.cpp"

namespace {
uint8_t* g_obj = nullptr;                                                   // the object under test: the writers below scribble on its fields

void scribble() {
    static const uint32_t offs[] = {0x609, 0x602, 0x605, 0x606, 0x604, 0x608, 0x603, 0x60A, 0x607, 0x60D, 0x60E, 0x671, 0x615, 0x611, 0x60F, 0x619, 0x6C1};
    const uint32_t r = lab::ret32();
    if (r & 3) return;
    const uint32_t o = offs[(r >> 4) % (sizeof offs / sizeof offs[0])];
    lab::put32(g_obj, o, lab::ret32());
}
uint32_t __fastcall M43BBF0(void* self, void*, void* stream) {
    lab::rec(0x0043BBF0, self, stream);
    uint32_t r = lab::ret32();
    const uint32_t sel = lab::ret32();
    if ((sel & 3) == 0) r &= 0xFFFFFF00u;                                    // AL = 0 -> early return
    else if ((r & 0xFFu) == 0) r |= 1u + ((sel >> 8) & 0x7Fu);              // AL != 0 -> the save continues
    return r;
}
uint32_t __fastcall MWriteByte(void* stream, void*, uint32_t v) {
    lab::rec(0x0042BE00, stream, v);
    scribble();
    return lab::ret32();
}
uint32_t __fastcall MWriteDword(void* stream, void*, uint32_t v) {
    lab::rec(0x0042BDC0, stream, v);
    scribble();
    return lab::ret32();
}
uint32_t __fastcall MWriteHandle(void* stream, void*, uint32_t v) {
    lab::rec(0x0042C0B0, stream, v);
    scribble();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00561C80, 292, ZOnScreenDisplay_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00561C80;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&M43BBF0);
    cm.mock(0x0042BE00, (void*)&MWriteByte);
    cm.mock(0x0042BDC0, (void*)&MWriteDword);
    cm.mock(0x0042C0B0, (void*)&MWriteHandle);
    cm.sites({0x00561C89, 0x00561CA2, 0x00561CB2, 0x00561CC2, 0x00561CD2, 0x00561CE2, 0x00561CF2, 0x00561D02, 0x00561D12, 0x00561D22, 0x00561D32, 0x00561D42, 0x00561D50,
              0x00561D5E, 0x00561D6C, 0x00561D7C, 0x00561D8A, 0x00561D98});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x700];
    alignas(16) uint8_t stream[0x20];
    g_obj = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZOnScreenDisplay_vf005(self, nullptr, stream); });
    }
}
