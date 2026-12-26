// Differential test: ZROOM_vf110 (0x0044ED60) against the original code. Lab v2: every callee is mocked.
//   0x004555F0  __thiscall(room, stream) RET 4        ZTreeGroup_vf110
//   0x005BF8E0  __thiscall(stream) plain RET          peek tag; only AL defined (the mock returns random junk above it); scripted so every comparison (==2, !=0xFF, !=0xFF, ==3) goes both ways
//   0x005C0150  __thiscall(stream, float* dst, 3) RET 8   writes 3 dwords into a stack local (12 bytes; the original has two of them back to back in a 0x18 frame)
//   0x005C0240  __thiscall(stream, uint32_t* dst, 1) RET 8   (a `jmp 0x005C0460` thunk, ECX = stream) writes 1 dword: into this->0x8B, this->0x87 or into a stack local
//   0x005BF900  naked __thiscall(stream) plain RET    like the real callee, about half of the time it returns WITHOUT writing EAX fully (EAX = (entry EAX & 0xFFFFFF00) | 0xFF, the
//                                                     `mov al,[edx]` early exit), else a full random EAX. The entry EAX the original carries into it is the masked flags dword
//                                                     (this->0x30 & 0xFCFFFFFF as stored, after slot 213 may have rewritten it); the full 32-bit EAX is compared
//   vtable slot 213 of the room (4, 0)                the mock rewrites this->0x30 so the re-read of that dword (after slot 213) is checked
// The stack-local destination pointers differ between the original's frame and ours, so the mocks log a TAG instead of the address (1 = this+0x8B, 2 = this+0x87, 3 = somewhere
// on this thread's stack); the dword written through a stack pointer is scripted and then steers the `ref != 0` test (zero about 40% of the time). The 0x005BF900 mock also rewrites
// this->0x30 half of the time: the original stores the masked flags BEFORE that call, so its post-state shows whether ours did the same.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZROOM_vf110.cpp"

namespace {
uint8_t* g_room = nullptr;

uint32_t ptrTag(const void* p) {
    if (p == g_room + 0x8B) return 1;
    if (p == g_room + 0x87) return 2;
    const NT_TIB* tib = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    if (p >= tib->StackLimit && p < tib->StackBase) return 3;
    return 4;
}
uint32_t __fastcall Mock5BF8E0(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    const uint32_t r = lab::ret32();
    static const uint8_t k[] = {2, 3, 0xFF, 0, 1, 2, 0xFF, 3, 0x42};
    return (r & 0xFFFFFF00u) | k[(r >> 8) % sizeof k];
}
uint32_t __fastcall Mock5C0150(void* self, void*, float* dst, uint32_t n) {
    lab::rec(0x005C0150, self, ptrTag(dst), n);
    for (uint32_t k = 0; k < n; ++k) lab::put32(dst, k * 4, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall Mock5C0240(void* self, void*, uint32_t* dst, uint32_t n) {
    lab::rec(0x005C0240, self, ptrTag(dst), n);
    for (uint32_t k = 0; k < n; ++k) {
        const uint32_t v = lab::ret32();
        lab::put32(dst, k * 4, (v % 5 < 2) ? 0u : v);
    }
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    if (lab::ret32() & 1) lab::put32(g_room, 0x30, lab::ret32());
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                   // first record byte 0xFF: only AL written, the rest is the entry EAX
    return lab::ret32();
}
__declspec(naked) void Mock5BF900() {       // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
uint32_t __fastcall Slot213(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(213, self, a, b);
    if (lab::ret32() & 1) lab::put32(self, 0x30, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044ED60, 191, ZROOM_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0044ED60;
    lab::MockVT vt;
    vt.set(213, (void*)&Slot213);
    lab::CallMocks cm;
    cm.mock(0x004555F0, (void*)&lab::MockU32<0x004555F0, uint32_t>::fn);
    cm.mock(0x005BF8E0, (void*)&Mock5BF8E0);
    cm.mock(0x005C0150, (void*)&Mock5C0150);
    cm.mock(0x005C0240, (void*)&Mock5C0240);
    cm.mock(0x005BF900, (void*)&Mock5BF900);
    cm.sites({0x0044ED6C, 0x0044ED73, 0x0044ED85, 0x0044ED93, 0x0044ED9A, 0x0044EDAE, 0x0044EDB5, 0x0044EDC9, 0x0044EDD0, 0x0044EDEA, 0x0044EE12});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t room[0xC0], stream[0x40];
    g_room = room;
    lab::Scene sc;
    sc.add(room, sizeof room);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, room, sizeof room);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(room, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(room, stream); }, [&] { return h2::impl::ZROOM_vf110(room, nullptr, stream); });
    }
}
