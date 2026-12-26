// Differential test: ZLIST_vf006 (0x00444F50) against the original code. Lab v2: the direct calls are mocked (tests/lab/callmock.h), the stream (ZLoadGame) and the list sub-objects through mock vtables:
//   0x0043BC30  __thiscall(this, load), RET 4: random full EAX whose AL is zero about half of the time (early exit; upper bits random, only AL is tested)
//   0x004DFA10  __cdecl(0x1C): zero about half of the time, else a random non-zero value (never dereferenced)
//   0x005ADE50  __thiscall(a, b), RET 8: random full EAX (the real one returns its ECX); the original stores exactly this result in this+0x18 / +0x1C
//   sub-object slot 0 (scalar deleting destructor, __thiscall(1)): logs, returns a random EAX
//   stream slot 5 (0x14), __thiscall(&flag): the original passes the address of its own ARGUMENT SLOT; the mock logs the dword in it BEFORE writing (the stream pointer on the first call, the
//               first call's value on the second when the callee did not write) and then writes 0 / non-zero / nothing; the address itself is not logged (stack addresses differ between runs)
//   stream slot 6 (0x18), __thiscall(&buf, 4), RET 8: writes a scripted dword (4 bytes, what a real ZLoadGame::Get writes for a count of 4); the log carries the count
//   stream slot 10 (0x28), __thiscall(obj), RET 4: naked EAX pass-through mock that sometimes returns without writing EAX, sometimes writes only AL, sometimes a full EAX; the last of its calls
//               decides bits 8..31 of the result, so the test fails if the reimplementation does not preload EAX with the list object like the original
// The FULL EAX is compared. The frame slots (flag, a, b) are sized like the original's frame (3 + 1 dwords) but the mocks write 4 bytes each, as the real callees do for a count of 4.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIST_vf006.cpp"

namespace {
uint32_t __fastcall M43BC30(void* self, void*, void* load) {
    lab::rec(0x0043BC30, self, load);
    uint32_t r = lab::ret32();
    if (lab::ret32() & 1) r &= 0xFFFFFF00u;                         // AL == 0 (stop)
    else if ((r & 0xFFu) == 0) r |= 0x01u;
    return r;
}
uint32_t __cdecl M4DFA10(uint32_t size) {
    lab::rec(0x004DFA10, nullptr, size);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall M5(void* st, void*, uint32_t out) {
    uint32_t* const o = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(out));
    lab::rec(5, st, *o);
    switch (lab::ret32() % 4) {
        case 0: *o = 0u; break;
        case 1: break;                                               // writes nothing: the slot keeps its value
        default: *o = lab::ret32() | 1u; break;
    }
    return lab::ret32();
}
uint32_t __fastcall M6(void* st, void*, uint32_t buf, uint32_t n) {
    lab::rec(6, st, n);
    *reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(buf)) = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl H10(void* self, uint32_t eaxIn, uint32_t p) {
    lab::rec(10, self, p);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M10() {              // __thiscall (obj), RET 4: calls H10(ecx, eax, obj) and returns its result in EAX
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H10
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00444F50, 317, ZLIST_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00444F50;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&M43BC30);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.sites({0x00444F71, 0x00444FE7, 0x0044500C, 0x0044503E, 0x0044505C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt, svt;
    vt.set(5, (void*)&M5);
    vt.set(6, (void*)&M6);
    vt.set(10, (void*)&M10);
    svt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];                             // the object is 0x20 bytes; the tail is a guard
    alignas(16) uint8_t stream[0x20];
    alignas(16) uint8_t sub[2][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(sub[0], sizeof sub[0]);
    sc.add(sub[1], sizeof sub[1]);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, sub[0], sizeof sub[0]);
        lab::fill(c.rng, sub[1], sizeof sub[1]);
        lab::putp(stream, 0, vt.slot);
        lab::putp(sub[0], 0, svt.slot);
        lab::putp(sub[1], 0, svt.slot);
        lab::putp(self, 0x18, (c.rng.u32() & 1) ? (void*)sub[0] : nullptr);
        lab::putp(self, 0x1C, (c.rng.u32() & 1) ? (void*)sub[1] : nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZLIST_vf006(self, nullptr, stream); });
    }
}
