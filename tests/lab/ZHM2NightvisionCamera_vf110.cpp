// Differential test: ZHM2NightvisionCamera_vf110 (0x004EEE10) against the original code. Lab v2: the direct calls are mocked:
//   0x004300F0  __thiscall(this, stream), RET 4. Logs this->0x0C as it is AT the call (the store of the ClassInfo pointer must come before it), then scribbles this->0x0C, so the post-state
//               shows that the store was not repeated afterwards. Returns a random full EAX (ignored by the original).
//   0x005C0240  `jmp 0x005C0460`: __thiscall on the stream (stream, dest, count) RET 8. Logs the dword at dest AS IT IS at the call (the dwords +0x19F / +0x1A3 must already be zero when they are
//               the destination), then writes a scripted dword into dest. Returns a random full EAX: it is the entry EAX of 0x005BF900 when the second 0x005C0240 call was made.
//   0x005BF8E0  __thiscall(stream), no stack args: returns a random full EAX whose AL is 0x0B about half of the time (both `cmp al,0x0B` branches, in both calls).
//   0x005BF900  naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF), otherwise a full random EAX. The partial
//               case is only right if the entry EAX was the result of the last call before it (the preload thunk of the reimplementation).
// The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2NightvisionCamera_vf110.cpp"

namespace {
uint32_t __fastcall M4300F0(void* self, void*, void* stream) {
    lab::rec(0x004300F0, self, stream);
    lab::g_env.log.push_back(lab::get32(self, 0x0C));
    lab::put32(self, 0x0C, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C0240(void* stream, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0240, stream, dest, count);
    lab::g_env.log.push_back(lab::get32(dest, 0));
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5BF8E0(void* stream, void*) {
    lab::rec(0x005BF8E0, stream);
    uint32_t r = lab::ret32();
    if (lab::ret32() & 1) r = (r & 0xFFFFFF00u) | 0x0Bu;
    return r;
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                           // first record byte 0xFF: only AL written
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

LAB_TEST(0x004EEE10, 117, ZHM2NightvisionCamera_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004EEE10;
    lab::CallMocks cm;
    cm.mock(0x004300F0, (void*)&M4300F0);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x004EEE21, 0x004EEE31, 0x004EEE50, 0x004EEE5E, 0x004EEE65, 0x004EEE73, 0x004EEE7A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1C0];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2NightvisionCamera_vf110(self, nullptr, stream); });
    }
}
