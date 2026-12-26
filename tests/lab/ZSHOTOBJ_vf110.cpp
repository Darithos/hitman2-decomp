// Differential test: ZSHOTOBJ_vf110 (0x00486470) against the original code. Lab v2 mocks (tests/lab/callmock.h):
//   0x0047E340  __thiscall(this, stream) RET 4: logs, random full EAX (dead: overwritten by `lea eax,[esi+0x18]`)
//   0x005C0240  __thiscall on the stream (stream, int* dest, count) RET 8 (the real one is `jmp 0x005C0460`): logs the DESTINATION POINTER and the count, writes a scripted dword through it
//               (so a wrong destination shows in the post-state) and returns a random FULL EAX (the real callee writes all of EAX on every path); it is the value that is in EAX when the
//               original calls 0x005BF900 on the AL == 8 path
//   0x005BF8E0  __thiscall(stream), no stack args: logs the stream and the current dword [this+0x1C] (the original zeroes it BEFORE this call); returns a random full EAX whose AL is 8
//               about 40% of the time (also with random upper bytes: only AL is compared with 8), else another AL (0, 7, 9, 0xFF, random)
//   0x005BF900  __thiscall(stream), no stack args: a NAKED pass-through mock. Like the real callee it sometimes returns WITHOUT writing EAX but AL (EAX = (entry EAX & 0xFFFFFF00) | 0xFF)
//               and logs its entry EAX; so the full EAX of the result is only right when the entry EAX was the result of the right predecessor (the preload thunk in the reimplementation).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSHOTOBJ_vf110.cpp"

namespace {
uint8_t* g_self = nullptr;

uint32_t __fastcall M5C0240(void* stream, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0240, stream, dest, count);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5BF8E0(void* stream, void*) {
    lab::rec(0x005BF8E0, stream);
    lab::g_env.log.push_back(lab::get32(g_self, 0x1C));
    const uint32_t r = lab::ret32();
    uint32_t al;
    switch (r & 7u) {
        case 0: case 1: case 2: al = 8u; break;
        case 3: al = 0u; break;
        case 4: al = 7u; break;
        case 5: al = 9u; break;
        case 6: al = 0xFFu; break;
        default: al = (lab::ret32() & 0xFFu); break;
    }
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    lab::g_env.log.push_back(eaxIn);                                           // the EAX the caller has at this call
    const uint32_t r = lab::ret32();
    if (r & 1u) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                          // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void M5BF900() {          // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00486470, 69, ZSHOTOBJ_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                  // RET 4
    const Fn original = (Fn)0x00486470;
    lab::g_env.log.reserve(1u << 14);                                          // pre-size the mock log: a heap growth (syscall) inside the single-stepped original can kill the lab host
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&lab::MockU32<0x0047E340, void*>::fn);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00486479, 0x00486486, 0x00486496, 0x004864A4, 0x004864AB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], stream[0x20];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSHOTOBJ_vf110(self, nullptr, stream); });
    }
    g_self = nullptr;
}
