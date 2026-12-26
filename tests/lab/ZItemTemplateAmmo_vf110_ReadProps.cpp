// Differential test: ZItemTemplateAmmo_vf110_ReadProps (0x00478670) against the original code. All eleven direct call sites are mocked (tests/lab/callmock.h):
//   0x00472B90  __thiscall(this, stream), result ignored
//   0x005C0460 / 0x005C0240  __thiscall on the stream (stream, int* dest, count): the mock writes a scripted int into dest. 0x005C0240 is the 5-byte thunk
//               `jmp 0x005C0460` and is a separate callee for the original (two sites call it)
//   0x005C0150  same with a float. One 0x005C0460 call passes the address of the function's OWN ARGUMENT SLOT (a stack address that differs between the
//               original and our version): the mock logs such a pointer by value (the slot's content before the call = the stream pointer) and writes the int into it
//   0x005BF8E0  __thiscall(stream): AL = 3 about half of the time (and other bytes), bits 8..31 junk; only AL is compared by the original. When AL != 3 its FULL result is the
//               entry EAX of 0x005BF900 (0x00478716 path)
//   0x005BF900  __thiscall(stream): naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF), otherwise a
//               full random EAX. The full EAX is compared on both paths; the partial case is only right if the entry EAX was the optional 0x005C0460 result (type byte 3) or the
//               0x005BF8E0 result (otherwise): the preload thunk of the reimplementation. The 0x005C0460 / 0x005C0240 mocks therefore return a random full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemTemplateAmmo_vf110_ReadProps.cpp"

namespace {
uint8_t* g_lo = nullptr;                                                 // the template object: pointers into it are logged, other pointers (stack) by value
uint8_t* g_hi = nullptr;

template <uint32_t ADDR> uint32_t __fastcall ZItemTemplateAmmo_vf110_ReadInt(void* self, void*, void* dest, uint32_t count) {
    const bool inObj = (uint8_t*)dest >= g_lo && (uint8_t*)dest < g_hi;
    lab::rec(ADDR, self, inObj ? (uint32_t)(uintptr_t)dest : 0xFFFF0000u, count, inObj ? 0u : lab::get32(dest, 0));
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
void __fastcall ZItemTemplateAmmo_vf110_ReadFloat(void* self, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0150, self, dest, count);
    lab::put32(dest, 0, lab::specialF32(lab::g_env.ret));
}
uint32_t __fastcall ZItemTemplateAmmo_vf110_M5BF8E0(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    const uint32_t k = lab::ret32();
    const uint32_t al = (k & 0x30u) != 0 ? 3u : ((k >> 8) & 0xFFu);      // 3 in three out of four cases, else a random byte (which can be 3 as well)
    return (lab::ret32() & 0xFFFFFF00u) | al;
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

LAB_TEST(0x00478670, 176, ZItemTemplateAmmo_vf110_ReadProps) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00478670;
    lab::CallMocks cm;
    cm.mock(0x00472B90, (void*)&lab::MockU32<0x00472B90, uint32_t>::fn);
    cm.mock(0x005C0460, (void*)&ZItemTemplateAmmo_vf110_ReadInt<0x005C0460>);
    cm.mock(0x005C0240, (void*)&ZItemTemplateAmmo_vf110_ReadInt<0x005C0240>);
    cm.mock(0x005C0150, (void*)&ZItemTemplateAmmo_vf110_ReadFloat);
    cm.mock(0x005BF8E0, (void*)&ZItemTemplateAmmo_vf110_M5BF8E0);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00478679, 0x00478686, 0x00478696, 0x004786A6, 0x004786B4, 0x004786CE, 0x004786DE, 0x004786E5, 0x004786F9, 0x00478700, 0x00478716});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB0];
    alignas(16) uint8_t stream[0x20];
    g_lo = self;
    g_hi = self + sizeof self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZItemTemplateAmmo_vf110_ReadProps(self, nullptr, stream); });
    }
}
