// Differential test: ZExplosive_vf110 (0x00504440) against the original code. Lab v2: every direct callee is mocked (tests/lab/callmock.h):
//   0x0047E340  __stdcall(stream), a bare `ret 4` in the game: logs the argument
//   0x005BF8E0  __thiscall(stream), no stack args: the record type. Three call sites; each call returns AL = 0x0A / 0x08 / 0x0B / another value, with random upper bytes (they reach EAX)
//   0x005C0250 / 0x005C0150 / 0x005C0260 / 0x005C0240 / 0x005C0460   __thiscall on the stream (dest, count) RET 8: log the stream, the count and the destination as an offset into
//               `this` (or a "stack" marker for the function's own argument slot, whose dword AT the call is logged: the original passes the slot that still holds the stream pointer),
//               and write EXACTLY what the real reader writes (word / float / byte / dword / dword per element); the stack-slot call sometimes writes nothing. 0x005C0240 and
//               0x005C0460 return a random full EAX (the latter is what 0x005BF900 sees in EAX when the third type is 0x0B).
//   0x00424330  __thiscall(sys98, ref), RET 4: logs ECX (the helper object at g_pSysInterface+0x98) and the reference read back from the slot; random full EAX (stored at this+0x3A)
//   0x005BF900  __thiscall(stream), no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
//               otherwise a full random EAX. The full EAX is compared, so the partial case is only right if the entry EAX was the right previous result (preload thunk).
// Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf). Post-state: the object.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZExplosive_vf110.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t destId(const void* dest) {
    const uint8_t* d = static_cast<const uint8_t*>(dest);
    return (d >= g_self && d < g_self + 0x80) ? (uint32_t)(d - g_self) : 0xA11CA11Cu;
}
uint32_t __stdcall M47E340(void* stream) {
    lab::rec(0x0047E340, nullptr, stream);
    return lab::ret32();
}
uint32_t __fastcall M5BF8E0(void* stream, void*) {
    lab::rec(0x005BF8E0, stream);
    const uint32_t r = lab::ret32();
    static const uint8_t t[] = {0x0A, 0x08, 0x0B, 0x0A, 0x08, 0x0B, 0x00, 0xFF, 0x3F, 0x8A};
    return (lab::ret32() & 0xFFFFFF00u) | t[r % sizeof t];
}
uint32_t __fastcall M5C0250(void* stream, void*, uint8_t* dest, uint32_t count) {          // word
    lab::rec(0x005C0250, stream, destId(dest), count);
    const uint16_t v = static_cast<uint16_t>(lab::ret32());
    memcpy(dest, &v, 2);
    return lab::ret32();
}
uint32_t __fastcall M5C0150(void* stream, void*, uint8_t* dest, uint32_t count) {          // float
    lab::rec(0x005C0150, stream, destId(dest), count);
    lab::put32(dest, 0, lab::specialF32(lab::g_env.ret));
    return lab::ret32();
}
uint32_t __fastcall M5C0260(void* stream, void*, uint8_t* dest, uint32_t count) {          // byte
    lab::rec(0x005C0260, stream, destId(dest), count);
    *dest = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C0460(void* stream, void*, uint8_t* dest, uint32_t count) {          // dword
    lab::rec(0x005C0460, stream, destId(dest), count);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C0240(void* stream, void*, uint8_t* dest, uint32_t count) {          // dword into the original's stack slot
    const uint32_t id = destId(dest);
    lab::rec(0x005C0240, stream, id, count);
    lab::g_env.log.push_back(lab::get32(dest, 0));                  // the slot AT the call (the stream pointer)
    const uint32_t r = lab::ret32();
    if (r & 3) lab::put32(dest, 0, (r & 4) ? (r >> 8) : lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void M5BF900() {                                  // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
}

LAB_TEST(0x00504440, 188, ZExplosive_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                // RET 4
    const Fn original = (Fn)0x00504440;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&M47E340);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005C0250, (void*)&M5C0250);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005C0150, (void*)&M5C0150);
    cm.mock(0x005C0260, (void*)&M5C0260);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00504449, 0x00504450, 0x00504461, 0x00504468, 0x0050447A, 0x0050448F, 0x0050449F, 0x005044AC, 0x005044B9,
              0x005044C6, 0x005044D3, 0x005044DA, 0x005044EB, 0x005044F2});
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
                  [&] { return h2::impl::ZExplosive_vf110(self, nullptr, st); });
    }
}
