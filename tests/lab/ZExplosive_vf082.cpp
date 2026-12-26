// Differential test: ZExplosive_vf082 (0x00504580): vf62(0x20,0), vf62(0x10,0), 0x00455290(this), then a computed TAIL JUMP to slot 9 (+0x24) with EAX = the vtable pointer.
//   * slot 62 (RET 8) is a mock that logs this and both arguments, returns a random value and FLIPS the vtable pointer of this to the next of three vtables: the original re-reads
//     [this] before every call (mov edx,[esi] before the second call, mov eax,[esi] before the jump), so a reimplementation that caches the vtable pointer is caught by the log or by EAX;
//   * 0x00455290 (thiscall, no stack argument) is a mocked direct call (site 0x0050459F);
//   * slot 9 (RET 0) is a NAKED pass-through mock with the target's real convention that logs ECX and returns its ENTRY EAX unchanged half of the time (the original's EAX at the jump is the
//     vtable pointer: the reimplementation only matches if it preloads EAX the same way). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZExplosive_vf082.cpp"

namespace {
lab::MockVT* g_vt[3];
uint32_t __fastcall M62(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(62u, self, a, b);
    const void* cur = reinterpret_cast<const void*>(static_cast<uintptr_t>(lab::get32(self, 0)));
    for (int k = 0; k < 3; ++k) if (cur == g_vt[k]->slot) { lab::putp(self, 0, g_vt[(k + 1) % 3]->slot); break; }
    return lab::ret32();
}
uint32_t __cdecl H9(void* self, uint32_t eaxIn) {
    lab::rec(9u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock9() {
    __asm {
        push eax
        push ecx
        call H9
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00504580, 44, ZExplosive_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00504580;
    lab::CallMocks cm;
    cm.mock(0x00455290, (void*)&lab::MockU32<0x00455290>::fn);
    cm.sites({0x0050459F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt0, vt1, vt2;
    g_vt[0] = &vt0; g_vt[1] = &vt1; g_vt[2] = &vt2;
    for (lab::MockVT* v : g_vt) { v->set(62, (void*)&M62); v->set(9, (void*)&Mock9); }
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, g_vt[i % 3]->slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZExplosive_vf082(self, nullptr); });
    }
}
