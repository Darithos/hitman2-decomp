// Differential test: ZItemTemplateAmmo_vf005 (0x004789D0) against the original code. The three direct call sites are mocked (tests/lab/callmock.h):
//   0x00472C10  __thiscall(this, stream), result ignored
//   0x0042BDC0  __thiscall on the stream (stream, int), random EAX; it sometimes rewrites the template's array fields (+0x98 / 0x9C / 0xA4 / 0xA8) and swaps
//               the stream's vtable pointer between two mock tables (the original reads all of these AFTER the call)
// and virtual slot 4 of the stream (raw write: pointer, byte count). The original ends with `mov al,1`, so EAX is the last slot-4 result with the low byte replaced by 1.
// The two vtables differ only in the slot number the mock logs, so reading the vtable at the wrong time shows up in the call log.
//
// EAX at the last slot-4 call (review fix): the original reaches `CALL [EAX+0x10]` with EAX = the stream's vtable pointer (`MOV EAX,[EDI]`), and real slot-4 methods can return
// without writing EAX (a bare `ret 4`, 0x0047E340) or write only AL, which hands that pointer back. The slot-4 mocks are NAKED pass-through stubs (the EAX at the call is handed to a
// handler): about one call in four they return WITHOUT touching EAX, one in four write only AL, the rest return a full scripted EAX. The vtable pointers differ between the two tables,
// and the full 32-bit EAX is compared, so a plain C++ call (EAX = whatever the compiler held) is detected.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemTemplateAmmo_vf005.cpp"

namespace {
uint8_t* g_obj = nullptr;
lab::MockVT g_vtA, g_vtB;

uint32_t __fastcall ZItemTemplateAmmo_vf005_M42BDC0(void* stream, void*, uint32_t value) {
    lab::rec(0x0042BDC0, stream, value);
    const uint32_t k = lab::ret32();
    if (k & 1) lab::put32(g_obj, 0x98, lab::ret32());
    if (k & 2) lab::put32(g_obj, 0x9C, lab::ret32());
    if (k & 4) lab::put32(g_obj, 0xA4, lab::ret32());
    if (k & 8) lab::put32(g_obj, 0xA8, lab::ret32());
    if (k & 16) lab::putp(stream, 0, (k & 32) ? g_vtA.slot : g_vtB.slot);
    return lab::ret32();
}

// slot 4 of the stream (RET 8): args (pointer, byte count). eaxIn = the EAX the caller had at the call.
uint32_t __cdecl H4(uint32_t slot, void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(slot, self, a[0], a[1]);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;                                                   // bare ret: the caller's EAX comes back
    case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);          // only AL written
    default: return lab::ret32();                                           // EAX fully written
    }
}
__declspec(naked) void M4A() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        push 4
        call H4
        add  esp, 16
        ret  8
    }
}
__declspec(naked) void M4B() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        push 0x104
        call H4
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x004789D0, 97, ZItemTemplateAmmo_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004789D0;
    lab::CallMocks cm;
    cm.mock(0x00472C10, (void*)&lab::MockU32<0x00472C10, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&ZItemTemplateAmmo_vf005_M42BDC0);
    cm.sites({0x004789D9, 0x004789E7, 0x00478A0D});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_vtA.set(4, (void*)&M4A);
    g_vtB.set(4, (void*)&M4B);
    alignas(16) uint8_t self[0xB0];
    alignas(16) uint8_t stream[0x20];
    g_obj = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, (i & 1) ? g_vtA.slot : g_vtB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZItemTemplateAmmo_vf005(self, nullptr, stream); });
    }
}
