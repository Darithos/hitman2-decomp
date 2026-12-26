// Differential test: ZHM2OverlayCamera_vf110 (0x004EF550) against the original code. Lab v2: the direct calls are mocked:
//   0x004300F0  __thiscall(this, stream), RET 4. Logs this->0x0C as it is AT the call (the store of the ClassInfo pointer must come before it), then scribbles this->0x0C, so the post-state
//               shows that the store was not repeated afterwards. Returns a random full EAX (ignored by the original).
//   0x005C0240  `jmp 0x005C0460`: __thiscall on the stream (stream, dest, count) RET 8. Writes a scripted dword into dest. Result ignored by the original.
//   0x005C0150  __thiscall on the stream (stream, dest, count) RET 8. Writes a scripted dword into dest and returns a random full EAX: it is the entry EAX of 0x005BF900.
//   0x005BF900  naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF), otherwise a full random EAX. The partial
//               case is only right if the entry EAX was the 0x005C0150 result (the preload thunk of the reimplementation).
// The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2OverlayCamera_vf110.cpp"

namespace {
uint32_t __fastcall M4300F0(void* self, void*, void* stream) {
    lab::rec(0x004300F0, self, stream);
    lab::g_env.log.push_back(lab::get32(self, 0x0C));
    lab::put32(self, 0x0C, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall MRead(void* stream, void*, void* dest, uint32_t count) {      // shared body of 0x005C0240 and 0x005C0150 (they differ only in the logged id)
    lab::put32(dest, 0, lab::ret32());
    (void)stream; (void)count;
    return lab::ret32();
}
uint32_t __fastcall M5C0240(void* stream, void* edx, void* dest, uint32_t count) {
    lab::rec(0x005C0240, stream, dest, count);
    return MRead(stream, edx, dest, count);
}
uint32_t __fastcall M5C0150(void* stream, void* edx, void* dest, uint32_t count) {
    lab::rec(0x005C0150, stream, dest, count);
    return MRead(stream, edx, dest, count);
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

LAB_TEST(0x004EF550, 65, ZHM2OverlayCamera_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004EF550;
    lab::CallMocks cm;
    cm.mock(0x004300F0, (void*)&M4300F0);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005C0150, (void*)&M5C0150);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x004EF560, 0x004EF570, 0x004EF580, 0x004EF587});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1C0];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2OverlayCamera_vf110(self, nullptr, stream); });
    }
}
