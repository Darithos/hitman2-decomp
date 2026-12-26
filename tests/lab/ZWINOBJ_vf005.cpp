// Differential test: ZWINOBJ_vf005 (0x004B98F0) against the original code. Lab v2: the six direct calls are mocked (tests/lab/callmock.h):
//   0x0043BBF0 (base save, 1 stack arg)   0x0042BDC0 x4 (stream->Put32(value))   0x0042BE00 (stream->Put8(value))
// and the vtable calls are mocked: stream slot 4 (write(ptr, n): the mock logs the pointer, the count and the bytes it points at) and this->vtable slot 134 (the last call).
//  * EVERY mock may scribble over a field of the object that is read AFTER it (and swap the stream between two vtables), so a value read too early shows up in the log;
//  * the slot-134 mock is a naked function that, like a real override can, sometimes returns WITHOUT writing EAX (EAX = the EAX it was entered with = the 0x0042BE00 result):
//    the original ends `mov al,1`, so the full EAX that comes back is (that EAX & 0xFFFFFF00) | 1 and the full 32 bits are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJ_vf005.cpp"

namespace {
alignas(16) uint8_t g_self[0x100];                    // the object (ZWINOBJ is 0x98 bytes)
alignas(16) uint8_t g_stream[0x20];
lab::MockVT g_vtSelf, g_vtStreamA, g_vtStreamB;       // two stream vtables: the mocks swap between them, so a vtable read too early is caught

void scribble() {
    const uint32_t r = lab::ret32();
    if (r & 1) {
        static const uint32_t offs[] = {0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x44, 0x48, 0x94, 0x96};
        lab::put32(g_self, offs[(r >> 1) % (sizeof offs / sizeof offs[0])], lab::ret32());
    }
    if (lab::ret32() & 1) lab::putp(g_stream, 0, (lab::ret32() & 1) ? g_vtStreamA.slot : g_vtStreamB.slot);
}
uint32_t __fastcall M43BBF0(void* self, void*, void* stream) { lab::rec(0x0043BBF0, self, stream); scribble(); return lab::ret32(); }
uint32_t __fastcall M42BDC0(void* stream, void*, uint32_t v) { lab::rec(0x0042BDC0, stream, v); scribble(); return lab::ret32(); }
uint32_t __fastcall M42BE00(void* stream, void*, uint32_t v) { lab::rec(0x0042BE00, stream, v); scribble(); return lab::ret32(); }
template <unsigned TAG> uint32_t __fastcall StreamWrite(void* self, void*, const void* p, uint32_t n) {
    lab::rec(4 + TAG, self, p, n);                    // p is inside the object under test: the same address on both sides
    for (uint32_t i = 0; i < n && i < 16; ++i) lab::g_env.log.push_back(static_cast<const uint8_t*>(p)[i]);
    scribble();
    return lab::ret32();
}
uint32_t __cdecl H134(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(134, self, arg);
    const uint32_t r = lab::ret32();
    scribble();
    if (r & 1) return eaxIn;                          // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M134() {                       // __thiscall, one stack argument (RET 4); calls H134(ecx, eax, arg) and returns its result
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H134
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004B98F0, 134, ZWINOBJ_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);       // RET 4; EAX: see the header of the reimplementation
    const Fn original = (Fn)0x004B98F0;
    g_vtSelf.set(134, (void*)&M134);
    g_vtStreamA.set(4, (void*)&StreamWrite<0>);
    g_vtStreamB.set(4, (void*)&StreamWrite<1000>);
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&M43BBF0);
    cm.mock(0x0042BDC0, (void*)&M42BDC0);
    cm.mock(0x0042BE00, (void*)&M42BE00);
    cm.sites({0x004B98F9, 0x004B9904, 0x004B990F, 0x004B992A, 0x004B9935, 0x004B995F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_stream, sizeof g_stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_stream, sizeof g_stream);
        lab::putp(g_self, 0, g_vtSelf.slot);
        lab::putp(g_stream, 0, c.rng.coin() ? g_vtStreamA.slot : g_vtStreamB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_stream); }, [&] { return h2::impl::ZWINOBJ_vf005(g_self, nullptr, g_stream); });
    }
}
