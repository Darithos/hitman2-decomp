// Differential test: ZBUTTON_vf110 (0x004BEA70) against the original code. Lab v2: all six direct calls are mocked.
//  * 0x004BEFD0 (ZCONTROL_vf110, 1 stack arg) logs this + stream and scribbles over this->0x70 and a few other fields (the base load comes first, the final stores overwrite it);
//  * 0x005C0460 (stream->ReadDwords(ptr, count), RET 8) is given the address of the original's own STACK ARGUMENT SLOT (ours: a local): it logs the slot's incoming value (= the stream
//    pointer) and count and then writes a scripted dword (0, 1, 2, random) or, sometimes, nothing (an unknown record type: the slot keeps the stream pointer value);
//  * 0x005C0240 (the same reader through a 5-byte jmp thunk) is called three times with this+0xA4 / +0xAC / +0xB0: it logs the pointer and writes a scripted dword through it;
//  * 0x005BF900 (skip) only logs.
// The `stream` argument is an arbitrary dword (the mocks never dereference it), including 0 and 1, so the "slot keeps the incoming value" path exercises mode == 0 / 1 / other too.
// The full EAX (mode == 0 ? 0 : mode - 1), the call log and the post-state (this->0x70 = 0x10 or 1, the three reader targets) are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZBUTTON_vf110.cpp"

namespace {
uint32_t __fastcall M4BEFD0(void* self, void*, void* stream) {
    lab::rec(0x004BEFD0, self, stream);
    lab::put32(self, 0x70, lab::ret32());
    lab::put32(self, 0x74, lab::ret32());
    lab::put32(self, 0x6C, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C0460(void* stream, void*, uint32_t* p, uint32_t n) {
    lab::rec(0x005C0460, stream, n);
    lab::g_env.log.push_back(*p);                                       // the slot's incoming value (the stack argument = the stream pointer)
    switch (lab::ret32() % 8) {
        case 0: *p = 0; break;
        case 1: *p = 1; break;
        case 2: *p = 2; break;
        case 3: *p = 0xFFFFFFFFu; break;
        case 4: *p = lab::ret32(); break;
        case 5: *p = lab::ret32() & 0xFFu; break;
        default: break;                                                 // nothing written
    }
    return lab::ret32();
}
uint32_t __fastcall M5C0240(void* stream, void*, uint32_t* p, uint32_t n) {
    lab::rec(0x005C0240, stream, p, n);
    *p = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BEA70, 119, ZBUTTON_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004BEA70;
    lab::CallMocks cm;
    cm.mock(0x004BEFD0, (void*)&M4BEFD0);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005BF900, (void*)&lab::MockU32<0x005BF900>::fn);
    cm.sites({0x004BEA79, 0x004BEA87, 0x004BEA97, 0x004BEAA7, 0x004BEAB7, 0x004BEABE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t s = c.rng.u32();
        switch (c.rng.below(6)) { case 0: s = 0; break; case 1: s = 1; break; case 2: s = 2; break; default: break; }
        void* stream = reinterpret_cast<void*>(static_cast<uintptr_t>(s));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZBUTTON_vf110(self, nullptr, stream); });
    }
}
