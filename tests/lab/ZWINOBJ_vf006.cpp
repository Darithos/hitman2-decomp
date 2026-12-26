// Differential test: ZWINOBJ_vf006 (0x004B9980) against the original code. Lab v2: the seven direct calls are mocked (tests/lab/callmock.h):
//   0x0047EC10 (this.vf138 thunk, no stack args)   0x0043BC30 (base load, 1 stack arg, only AL tested)   0x0042BDE0 x4 (stream->Get32(ptr))   0x0042BE20 (stream->Get8(ptr))
// and the vtable calls are mocked: stream slot 6 (read(ptr, n): the mock FILLS the n bytes it is given) and this->vtable slot 135 (the last call).
//  * the Get32/Get8/read mocks write scripted bytes through their pointer argument, so the post-state shows the right pointer and size were passed;
//  * EVERY mock may scribble over a field of the object (and swap the stream between two vtables);
//  * 0x0043BC30 returns a value whose low byte is zero about a quarter of the time (upper bits random): the early `ret 4` path, EAX = the callee's full result;
//  * the slot-135 mock is a naked function that sometimes returns WITHOUT writing EAX (EAX = the EAX it was entered with = the 0x0042BE20 result): the original ends
//    `mov al,1`, so the full EAX that comes back is (that EAX & 0xFFFFFF00) | 1 and the full 32 bits are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJ_vf006.cpp"

namespace {
alignas(16) uint8_t g_self[0x100];                    // the object (ZWINOBJ is 0x98 bytes)
alignas(16) uint8_t g_stream[0x20];
lab::MockVT g_vtSelf, g_vtStreamA, g_vtStreamB;       // two stream vtables: the mocks swap between them, so a vtable read too early is caught

void scribble() {
    const uint32_t r = lab::ret32();
    if (r & 1) {
        static const uint32_t offs[] = {0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x44, 0x48, 0x94, 0x95, 0x96};
        lab::put32(g_self, offs[(r >> 1) % (sizeof offs / sizeof offs[0])], lab::ret32());
    }
    if (lab::ret32() & 1) lab::putp(g_stream, 0, (lab::ret32() & 1) ? g_vtStreamA.slot : g_vtStreamB.slot);
}
uint32_t __fastcall M47EC10(void* self, void*) { lab::rec(0x0047EC10, self); scribble(); return lab::ret32(); }
uint32_t __fastcall M43BC30(void* self, void*, void* stream) {
    lab::rec(0x0043BC30, self, stream);
    scribble();
    const uint32_t r = lab::ret32();
    const uint32_t hi = lab::ret32() & 0xFFFFFF00u;
    if ((r & 3) == 0) return hi;                      // AL == 0 (the real callee always ends `mov al,1`, so this path is only reachable here)
    return hi | (1u + ((r >> 2) % 255u));             // AL != 0
}
uint32_t __fastcall M42BDE0(void* stream, void*, uint32_t* p) {
    lab::rec(0x0042BDE0, stream, p);
    *p = lab::ret32();                                // the real callee reads a dword from the stream into *p
    scribble();
    return lab::ret32();
}
uint32_t __fastcall M42BE20(void* stream, void*, uint8_t* p) {
    lab::rec(0x0042BE20, stream, p);
    *p = static_cast<uint8_t>(lab::ret32());          // the real callee reads one byte
    scribble();
    return lab::ret32();                              // = the EAX the slot-135 call is entered with
}
template <unsigned TAG> uint32_t __fastcall StreamRead(void* self, void*, uint8_t* p, uint32_t n) {
    lab::rec(6 + TAG, self, p, n);
    for (uint32_t i = 0; i < n; ++i) p[i] = static_cast<uint8_t>(lab::ret32());
    scribble();
    return lab::ret32();
}
uint32_t __cdecl H135(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(135, self, arg);
    lab::g_env.log.push_back(lab::get32(self, 0x95));   // byte 0x95 must still be what the load left (the original sets it AFTER the call)
    const uint32_t r = lab::ret32();
    scribble();
    if (r & 1) return eaxIn;                          // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M135() {                       // __thiscall, one stack argument (RET 4); calls H135(ecx, eax, arg) and returns its result
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H135
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004B9980, 155, ZWINOBJ_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);       // RET 4; EAX: see the header of the reimplementation
    const Fn original = (Fn)0x004B9980;
    g_vtSelf.set(135, (void*)&M135);
    g_vtStreamA.set(6, (void*)&StreamRead<0>);
    g_vtStreamB.set(6, (void*)&StreamRead<1000>);
    lab::CallMocks cm;
    cm.mock(0x0047EC10, (void*)&M47EC10);
    cm.mock(0x0043BC30, (void*)&M43BC30);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x0042BE20, (void*)&M42BE20);
    cm.sites({0x004B9984, 0x004B9990, 0x004B99A4, 0x004B99AF, 0x004B99CA, 0x004B99D5, 0x004B99FD});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_stream, sizeof g_stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_stream, sizeof g_stream);
        lab::putp(g_self, 0, g_vtSelf.slot);
        lab::putp(g_stream, 0, c.rng.coin() ? g_vtStreamA.slot : g_vtStreamB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_stream); }, [&] { return h2::impl::ZWINOBJ_vf006(g_self, nullptr, g_stream); });
    }
}
