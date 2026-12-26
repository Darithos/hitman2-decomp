// Differential test: ZPianoWirePart_vf006 (0x005057E0) against the original code. Lab v2: the direct calls 0x0043BC30, 0x0042BE20, 0x0042BDE0 are mocked.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZPianoWirePart_vf006.cpp"

// 0x0043BC30: __thiscall (this, 1 stack arg). Only AL is tested: AL == 0 about half of the time (the whole EAX, incl. random upper bits, is the function's result then).
static uint32_t __fastcall ZPianoWirePart_vf006_Mock43BC30(void* self, void*, void* a) {
    lab::rec(0x0043BC30, self, a);
    uint32_t r = lab::ret32();
    if (lab::ret32() & 1u) r &= ~0xFFu;
    else if ((r & 0xFFu) == 0) r |= 0x40u;
    return r;
}
// 0x0042BE20 / 0x0042BDE0: __thiscall on the stream, 1 stack arg = a pointer INTO the part (this+0x18 / this+0x19). Log the pointer and the bytes it refers to.
template <unsigned ADDR, unsigned N> struct ZPianoWirePart_vf006_MockRead {
    static uint32_t __fastcall fn(void* self, void*, const void* p) {
        lab::rec(ADDR, self, p);
        for (unsigned i = 0; i < N; ++i) lab::g_env.log.push_back(static_cast<const uint8_t*>(p)[i]);
        return lab::ret32();
    }
};

LAB_TEST(0x005057E0, 52, ZPianoWirePart_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005057E0;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&ZPianoWirePart_vf006_Mock43BC30);
    cm.mock(0x0042BE20, (void*)&ZPianoWirePart_vf006_MockRead<0x0042BE20, 1>::fn);   // reads one byte at the pointer
    cm.mock(0x0042BDE0, (void*)&ZPianoWirePart_vf006_MockRead<0x0042BDE0, 4>::fn);   // reads one dword at the pointer; EAX upper bits reach our EAX
    cm.sites({0x005057E9, 0x005057FD, 0x00505808});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t arg[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZPianoWirePart_vf006(self, nullptr, arg); });
    }
}
