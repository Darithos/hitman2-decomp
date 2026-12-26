// Differential test: ZAllocMany_vf006 (0x004602B0) against the original code. Lab v2: the direct calls are mocked (tests/lab/callmock.h), the stream's slot 6 through a mock vtable:
//   0x0043F130  __thiscall(this, load), RET 4: returns a random full EAX whose AL is zero about half of the time (early exit; upper bits random: only AL is tested)
//   0x0042BE20 / 0x0042BDA0 / 0x0042C0E0 / 0x0042BDE0  __thiscall on the stream, RET 4, arg = destination pointer: write a scripted byte / word / dword / dword into it (the byte at
//               this+0x72 is zero half of the time: the original tests only that byte), log, return a random EAX (ignored by the original)
//   0x004DFA10  __cdecl(size), the caller pops it: logs the size, returns a random pointer (never dereferenced); a quarter of the time it REWRITES this+0x5C / this+0x64, so the test shows
//               that the original (and mine) re-read those fields from memory after the call
//   stream slot 6  __thiscall(ptr, size), RET 8: naked EAX pass-through mock (like ZLoadGame::Get it may return without writing EAX / write only AL / write a full EAX); it logs
//               (ptr, size) and a quarter of the time REWRITES this+0x60 / +0x68 / +0x6C (re-read after the first call, final store of +0x6C after the second call).
// The FULL EAX is compared: on the allocation path it is (second slot-6 result & 0xFFFFFF00) | 1, and when that call returns without writing EAX, the entry EAX = this+0x60 << 2.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAllocMany_vf006.cpp"

namespace {
uint8_t* g_self = nullptr;

void poke(unsigned off) {                                           // with probability 1/4: overwrite the dword at this+off with a scripted value
    if (g_self && (lab::ret32() & 3) == 0) lab::put32(g_self, off, lab::ret32());
}

uint32_t __fastcall M43F130(void* self, void*, void* load) {
    lab::rec(0x0043F130, self, load);
    uint32_t r = lab::ret32();
    if (lab::ret32() & 1) r &= 0xFFFFFF00u;                         // AL == 0 (stop)
    else if ((r & 0xFFu) == 0) r |= 0x01u;
    return r;
}
uint32_t __fastcall M42BE20(void* st, void*, void* dest) {
    lab::rec(0x0042BE20, st, dest);
    static_cast<uint8_t*>(dest)[0] = (lab::ret32() & 1) ? 0u : static_cast<uint8_t>(lab::ret32() | 1u);
    return lab::ret32();
}
uint32_t __fastcall M42BDA0(void* st, void*, void* dest) {
    lab::rec(0x0042BDA0, st, dest);
    const uint32_t v = lab::ret32();
    static_cast<uint8_t*>(dest)[0] = static_cast<uint8_t>(v);
    static_cast<uint8_t*>(dest)[1] = static_cast<uint8_t>(v >> 8);
    return lab::ret32();
}
uint32_t __fastcall M42C0E0(void* st, void*, void* dest) {
    lab::rec(0x0042C0E0, st, dest);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M42BDE0(void* st, void*, void* dest) {
    lab::rec(0x0042BDE0, st, dest);
    lab::put32(dest, 0, (lab::ret32() & 3) == 0 ? 0u : lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl M4DFA10(uint32_t size) {
    lab::rec(0x004DFA10, nullptr, size);
    poke(0x5C);
    poke(0x64);
    return lab::ret32();
}
uint32_t __cdecl H6(void* self, uint32_t eaxIn, uint32_t p, uint32_t n) {
    lab::rec(6, self, p, n);
    poke(0x60);
    poke(0x68);
    poke(0x6C);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M6() {               // __thiscall (ptr, size), RET 8: calls H6(ecx, eax, ptr, size) and returns its result in EAX
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H6
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x004602B0, 191, ZAllocMany_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004602B0;
    lab::CallMocks cm;
    cm.mock(0x0043F130, (void*)&M43F130);
    cm.mock(0x0042BE20, (void*)&M42BE20);
    cm.mock(0x0042BDA0, (void*)&M42BDA0);
    cm.mock(0x0042C0E0, (void*)&M42C0E0);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.sites({0x004602B9, 0x004602CE, 0x004602D9, 0x004602E9, 0x0046030B, 0x00460316, 0x00460322, 0x00460331});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(6, (void*)&M6);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    g_self = self;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZAllocMany_vf006(self, nullptr, stream); });
    }
    g_self = nullptr;
}
