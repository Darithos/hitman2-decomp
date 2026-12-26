// Differential test: ZExplosive_vf006 (0x00504D70) against the original code. Lab v2: all direct calls are mocked (tests/lab/callmock.h):
//   0x0043BC30(this, stream)      __thiscall RET 4; scripted EAX: AL == 0 about half of the time (the original then returns the callee's EAX unchanged, upper bytes random)
//   0x0042BE20 / 0x0042BDE0 / 0x0042BDA0(stream, dest)   __thiscall RET 4 "read 1 / 4 / 2 bytes into *dest": write EXACTLY that many scripted bytes through the pointer and log the
//                                 pointer as an offset into `this` (or a "stack" marker for the function's own argument slot, whose dword AT the call is logged: the original passes
//                                 the slot that still holds the stream pointer); the stack-slot call sometimes writes nothing (the slot keeps the stream pointer). Random full EAX.
//   0x00424330(sys98, ref)        __thiscall RET 4: logs ECX (the helper object at g_pSysInterface+0x98) and the reference read back from the slot (re-read after the loop)
// Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf). Two different `this` objects and streams. The post-state is the object (every field written by the mocks + this+0x3A).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZExplosive_vf006.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t destId(const void* dest) {                                  // offset into the object, or a marker (the original's stack slot / ours)
    const uint8_t* d = static_cast<const uint8_t*>(dest);
    return (d >= g_self && d < g_self + 0x80) ? (uint32_t)(d - g_self) : 0xA11CA11Cu;
}
uint32_t __fastcall M43BC30(void* self, void*, void* stream) {
    lab::rec(0x0043BC30, self, stream);
    const uint32_t r = lab::ret32();
    return (r & 0x10u) ? (r & 0xFFFFFF00u) : (r | 1u);              // AL == 0 (junk above), or AL != 0 (junk above)
}
uint32_t __fastcall M42BE20(void* stream, void*, uint8_t* p) {
    lab::rec(0x0042BE20, stream, destId(p));
    *p = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M42BDE0(void* stream, void*, uint8_t* p) {
    const uint32_t id = destId(p);
    lab::rec(0x0042BDE0, stream, id);
    if (id == 0xA11CA11Cu) {
        lab::g_env.log.push_back(lab::get32(p, 0));                 // the slot AT the call
        const uint32_t r = lab::ret32();
        if (r & 3) lab::put32(p, 0, (r & 4) ? (r >> 8) : lab::ret32());     // sometimes nothing: the stream pointer stays in the slot
    } else {
        lab::put32(p, 0, lab::ret32());
    }
    return lab::ret32();
}
uint32_t __fastcall M42BDA0(void* stream, void*, uint8_t* p) {
    lab::rec(0x0042BDA0, stream, destId(p));
    const uint16_t v = static_cast<uint16_t>(lab::ret32());
    memcpy(p, &v, 2);
    return lab::ret32();
}
}

LAB_TEST(0x00504D70, 209, ZExplosive_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                // RET 4
    const Fn original = (Fn)0x00504D70;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&M43BC30);
    cm.mock(0x0042BE20, (void*)&M42BE20);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x0042BDA0, (void*)&M42BDA0);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x00504D79, 0x00504D8D, 0x00504D98, 0x00504DA3, 0x00504DAE, 0x00504DB9, 0x00504DC4, 0x00504DCF,
              0x00504DDB, 0x00504DE6, 0x00504DF1, 0x00504DFC, 0x00504E07, 0x00504E12, 0x00504E1D, 0x00504E32});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x80];
    alignas(16) uint8_t stream[2][0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        sys.fill(c.rng);
        uint8_t* const self = obj[c.rng.u32() & 1];
        g_self = self;
        void* const st = stream[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); },
                  [&] { return h2::impl::ZExplosive_vf006(self, nullptr, st); });
    }
}
