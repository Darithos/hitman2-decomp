// Differential test: ZCHAROBJ_vf006 (0x004BAF00) against the original code. All 14 direct call sites are mocked (tests/lab/callmock.h):
//   0x004B9980 (this, stream) RET 4: returns a random full EAX; AL = 0 about a quarter of the time (the early-exit path returns the callee's whole EAX; that path cannot happen in the
//              real game, see the header of the reimplementation)
//   0x0042BDE0 (stream, int* dst) RET 4: logs the stream and WHERE dst points (an offset inside `this`, or a marker for the stack local: stack addresses are never logged), writes a random dword
//   0x0042BFA0 (stream, char** dst) RET 4: marker for the local, writes a random dword (the "string pointer": it reaches 0x005B2980 and 0x004029D0 as an argument)
//   0x005B2980 (zs, char*) RET 4: logs the argument (zs is a stack address: not logged) and writes the whole 0x80-byte ZString with random bytes
//   0x005B2B60 / 0x005B2C70 (this+0xA0, const ZString*) RET 4: log `this` and a HASH of the 0x80 bytes of the ZString argument (so a wrong object, a wrong frame offset or a ZString that is too
//              small is seen), write a random dword into the member
//   0x005B28D0 (zs) no stack args: logs a hash of the 0x80 ZString bytes
//   0x004029D0 __cdecl(p): logs p
//   0x00424330 (engine, ref) RET 4: random full EAX (the function returns (EAX & 0xFFFFFF00) | 1 of it and stores it into this+0x120)
// g_pSysInterface (0x006A8C64) is a pointer global (lab::SysIf, sysif.h); the engine object is at [sys+0x98]. The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCHAROBJ_vf006.cpp"

namespace {
uint8_t* g_thisBlk = nullptr;
size_t   g_thisLen = 0;
uint32_t Where(const void* p) {
    const uintptr_t a = reinterpret_cast<uintptr_t>(p), b = reinterpret_cast<uintptr_t>(g_thisBlk);
    return (a >= b && a < b + g_thisLen) ? static_cast<uint32_t>(a - b) : 0xF00D0000u;
}
uint32_t Hash(const void* p, size_t n) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    return h;
}
uint32_t __fastcall M4B9980(void* self, void*, void* stream) {
    lab::rec(0x004B9980, self, stream);
    const uint32_t r = lab::ret32();
    if ((r & 0x300) == 0) return r & 0xFFFFFF00u;                          // AL = 0 (a quarter of the cases)
    return (r & 0xFFFFFF00u) | (((r & 0xFFu) == 0) ? 1u : (r & 0xFFu));
}
uint32_t __fastcall M42BDE0(void* self, void*, uint32_t* dst) {
    lab::rec(0x0042BDE0, self, Where(dst));
    *dst = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M42BFA0(void* self, void*, uint32_t* dst) {
    lab::rec(0x0042BFA0, self, Where(dst));
    *dst = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M5B2980(void* zs, void*, uint32_t arg) {
    lab::rec(0x005B2980, nullptr, arg);
    for (int i = 0; i < 0x80 / 4; ++i) lab::put32(zs, i * 4, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5B2B60(void* self, void*, const void* zs) {
    lab::rec(0x005B2B60, self, Hash(zs, 0x80));
    lab::put32(self, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5B2C70(void* self, void*, const void* zs) {
    lab::rec(0x005B2C70, self, Hash(zs, 0x80));
    lab::put32(self, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* zs, void*) {
    lab::rec(0x005B28D0, nullptr, Hash(zs, 0x80));
    return lab::ret32();
}
void __cdecl M4029D0(uint32_t p) { lab::rec(0x004029D0, nullptr, p); }
} // namespace

LAB_TEST(0x004BAF00, 320, ZCHAROBJ_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004BAF00;
    lab::CallMocks cm;
    cm.mock(0x004B9980, (void*)&M4B9980);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x0042BFA0, (void*)&M42BFA0);
    cm.mock(0x005B2980, (void*)&M5B2980);
    cm.mock(0x005B2B60, (void*)&M5B2B60);
    cm.mock(0x005B2C70, (void*)&M5B2C70);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004BAF27, 0x004BAF3D, 0x004BAF49, 0x004BAF57, 0x004BAF62, 0x004BAF6E, 0x004BAF7C, 0x004BAF99, 0x004BAFAD, 0x004BAFBE, 0x004BAFD8, 0x004BAFEF, 0x004BAFF9, 0x004BB01A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[0x140 + 0x20];                  // the object is at least 0x128 bytes; the tail is a guard
    alignas(16) uint8_t stream[0x40];
    g_thisBlk = obj;
    g_thisLen = sizeof obj;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, stream); }, [&] { return h2::impl::ZCHAROBJ_vf006(obj, nullptr, stream); });
    }
}
