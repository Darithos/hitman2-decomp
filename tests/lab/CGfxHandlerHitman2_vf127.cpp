// Differential test: CGfxHandlerHitman2_vf127 (0x00533B70) against the original code. Lab v2: both direct calls are mocked:
//   0x00533B90  __thiscall, no stack args (the "destructor body": `mov [ecx],vtable ; jmp 0x004BBFE0` in the exe)        0x0043EE40  __cdecl, one stack arg, the caller pops it (the free)
// The destructor-body mock scribbles into `this` (the real one rewrites the vtable pointer and runs the base destructor), the free mock logs the pointer. EAX must be `this`.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CGfxHandlerHitman2_vf127.cpp"

namespace {
uint32_t __fastcall Mock533B90(void* self, void*) {
    lab::rec(0x00533B90, self);
    lab::put32(self, 0, lab::ret32());                              // vtable pointer rewritten
    lab::put32(self, 0x10, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl FreeMock(uint32_t p) {                             // plain RET: the original does `add esp, 4` itself
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00533B70, 30, CGfxHandlerHitman2_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // RET 4; EAX = this
    const Fn original = (Fn)0x00533B70;
    lab::CallMocks cm;
    cm.mock(0x00533B90, (void*)&Mock533B90);
    cm.mock(0x0043EE40, (void*)&FreeMock);
    cm.sites({0x00533B73, 0x00533B80});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t obj[2][0x40];                                // two different `this` objects: EAX must follow the pointer
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        uint32_t flags = c.rng.u32();                                // only bit 0 decides; vary the other bits and the other bytes too
        switch (i & 7) {
            case 0: flags = 0; break;
            case 1: flags = 1; break;
            case 2: flags = 0xFFFFFFFEu; break;                      // bit 0 clear, everything else set
            case 3: flags = 0xFFFFFFFFu; break;
            case 4: flags = 0x00000100u; break;                      // bit 8 set only: a byte test must NOT see it
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); },
                  [&] { return h2::impl::CGfxHandlerHitman2_vf127(self, nullptr, flags); });
    }
}
