// Differential test: ZLNKOBJ_vf005 (0x0047C0E0) against the original code.
//
// Direct callees mocked (tests/lab/callmock.h): 0x0043BBF0 (header save: AL = 0 about 1 time in 5, full random EAX), 0x00613420, 0x0042BDC0 / 0x0042BEC0 / 0x0042BE80 (stream
// operators: random EAX, they take the stream as `this`), 0x0047B670. Virtual: the stream (slot 4 = write(ptr, size), slot 9 = write(dword)), the list object at this+0x18 (slot 5 = count,
// slot 18 / 21 = iterator begin / next: they receive the pointer to the 12-byte local `it` and scribble over all 12 bytes of it; 21 returns a cell pointer or 0), and the object at
// this+0x54 (slot 0, a NAKED pass-through mock that returns its entry EAX unchanged about half of the time: the reimplementation must preload EAX = the last 0x0042BE80 result).
// The mocks log whether the `it` pointer they get is always the same address (the original uses one buffer in both loops). They also scribble on what the original re-reads after calls:
// this+0x18 (another list object, or null where the original tests it), this+0x54, this+0x20 (loop count, kept >= the current record number so the JNZ-compared loop terminates), the
// record sentinel +0x14 (set so that `q + 4 == sentinel` happens).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf005.cpp"

namespace {

constexpr int kRec = 8, kCell = 8;

struct W {
    uint8_t* self = nullptr;
    uint8_t* lstA = nullptr;
    uint8_t* lstB = nullptr;
    uint8_t* o54A = nullptr;
    uint8_t* o54B = nullptr;
    uint8_t (*cells)[8] = nullptr;
    uint8_t (*recs)[0x18] = nullptr;
    uint8_t* itFirst = nullptr;
    uint32_t iter = 0;
};
W E;

void scribble(bool nullOk) {
    const uint32_t r = lab::ret32();
    if ((r & 7) != 0) return;
    const uint32_t s = lab::ret32();
    switch ((r >> 3) % 5) {
        case 0: lab::putp(E.self, 0x18, (nullOk && (s & 1)) ? nullptr : ((s & 2) ? (void*)E.lstA : (void*)E.lstB)); break;
        case 1: lab::putp(E.self, 0x54, (s % 3 == 0) ? nullptr : ((s & 4) ? (void*)E.o54A : (void*)E.o54B)); break;
        case 2:
            if (E.iter == 0) lab::put32(E.self, 0x20, s % 5);
            else lab::put32(E.self, 0x20, E.iter >= 5 ? E.iter : E.iter + (s % 3));
            break;
        case 3: lab::put32(E.recs[(s >> 3) % kRec], 0x14, (s & 4) ? (uint32_t)(uintptr_t)E.cells[(s >> 4) % kCell] + 4 : s); break;
        default: lab::put32(E.recs[(s >> 3) % kRec], 0x14, 0); break;
    }
}

uint32_t __fastcall M43BBF0(void* self, void*, void* stream) {
    lab::rec(0x0043BBF0, self, stream);
    const uint32_t r = lab::ret32();
    return (r % 5 == 0) ? (r & 0xFFFFFF00u) : (r | 1u);
}
uint32_t __fastcall M613420(void* self, void*, void* stream) { lab::rec(0x00613420, self, stream); scribble(true); return lab::ret32(); }
uint32_t __fastcall M42BDC0(void* self, void*, uint32_t a) { lab::rec(0x0042BDC0, self, a); scribble(false); return lab::ret32(); }
uint32_t __fastcall M42BEC0(void* self, void*, void* a) { lab::rec(0x0042BEC0, self, a); scribble(false); return lab::ret32(); }
uint32_t __fastcall M42BE80(void* self, void*, void* a) { lab::rec(0x0042BE80, self, a); scribble(false); return lab::ret32(); }
uint32_t __fastcall M47B670(void* self, void*, void* stream) { lab::rec(0x0047B670, self, stream); scribble(false); return lab::ret32(); }

uint32_t __fastcall S4(void* self, void*, void* ptr, uint32_t size) {
    if (size == 0x10) ++E.iter;
    lab::rec(4, self, ptr, size);
    scribble(true);
    return lab::ret32();
}
uint32_t __fastcall S9(void* self, void*, uint32_t v) { lab::rec(9, self, v); scribble(true); return lab::ret32(); }
uint32_t __fastcall L5(void* self, void*) { lab::rec(5, self); scribble(true); return lab::ret32(); }
void fillIt(uint8_t* it) { for (int k = 0; k < 3; ++k) lab::put32(it, 4 * k, lab::ret32()); }
uint32_t __fastcall L18(void* self, void*, uint8_t* it) {
    if (!E.itFirst) E.itFirst = it;
    lab::rec(18, self, it == E.itFirst ? 1u : 0u);
    fillIt(it);
    scribble(false);
    return lab::ret32();
}
uint32_t __fastcall L21(void* self, void*, uint8_t* it) {
    if (!E.itFirst) E.itFirst = it;
    lab::rec(21, self, it == E.itFirst ? 1u : 0u);
    fillIt(it);
    scribble(false);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)E.cells[(r >> 2) % kCell];
}
uint32_t __cdecl H0(void* self, uint32_t eaxIn, void* stream) {
    lab::rec(0, self, stream);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : (r | 2u);
}
__declspec(naked) void V0() {                  // __thiscall, one stack argument (RET 4), may return without writing EAX
    __asm {
        mov  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H0
        add  esp, 12
        ret  4
    }
}

} // namespace

LAB_TEST(0x0047C0E0, 407, ZLNKOBJ_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0047C0E0;

    lab::MockVT vtStream, vtList, vtObj;
    vtStream.set(4, (void*)&S4);
    vtStream.set(9, (void*)&S9);
    vtList.set(5, (void*)&L5);
    vtList.set(18, (void*)&L18);
    vtList.set(21, (void*)&L21);
    vtObj.set(0, (void*)&V0);

    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&M43BBF0);
    cm.mock(0x00613420, (void*)&M613420);
    cm.mock(0x0042BDC0, (void*)&M42BDC0);
    cm.mock(0x0042BEC0, (void*)&M42BEC0);
    cm.mock(0x0042BE80, (void*)&M42BE80);
    cm.mock(0x0047B670, (void*)&M47B670);
    cm.sites({0x0047C0EC, 0x0047C11A, 0x0047C12E, 0x0047C15C, 0x0047C165, 0x0047C183, 0x0047C20F, 0x0047C232, 0x0047C23D, 0x0047C24B, 0x0047C259});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x20];
    alignas(16) uint8_t lstA[0x20], lstB[0x20];
    alignas(16) uint8_t o54A[0x20], o54B[0x20];
    alignas(16) uint8_t cells[kCell][8];
    alignas(16) uint8_t recs[kRec][0x18];
    E.self = self; E.lstA = lstA; E.lstB = lstB; E.o54A = o54A; E.o54B = o54B; E.cells = cells; E.recs = recs;

    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(lstA, sizeof lstA);
    sc.add(lstB, sizeof lstB);
    sc.add(o54A, sizeof o54A);
    sc.add(o54B, sizeof o54B);
    sc.add(cells, sizeof cells);
    sc.add(recs, sizeof recs);

    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, lstA, sizeof lstA);
        lab::fill(c.rng, lstB, sizeof lstB);
        lab::fill(c.rng, o54A, sizeof o54A);
        lab::fill(c.rng, o54B, sizeof o54B);
        lab::fill(c.rng, cells, sizeof cells);
        lab::fill(c.rng, recs, sizeof recs);
        lab::putp(stream, 0, vtStream.slot);
        lab::putp(lstA, 0, vtList.slot);
        lab::putp(lstB, 0, vtList.slot);
        lab::putp(o54A, 0, vtObj.slot);
        lab::putp(o54B, 0, vtObj.slot);
        lab::putp(self, 0x18, c.rng.below(6) == 0 ? nullptr : (c.rng.below(2) ? (void*)lstA : (void*)lstB));
        lab::putp(self, 0x1C, recs);
        lab::put32(self, 0x20, c.rng.below(5));
        lab::putp(self, 0x54, c.rng.below(4) == 0 ? nullptr : (c.rng.below(2) ? (void*)o54A : (void*)o54B));
        for (int k = 0; k < kRec; ++k) {
            const uint32_t m = c.rng.below(4);
            lab::put32(recs[k], 0x14, m == 0 ? 0u : (m == 1 ? (uint32_t)(uintptr_t)cells[c.rng.below(kCell)] + 4 : c.rng.u32()));
        }
        auto reset = [] { E.itFirst = nullptr; E.iter = 0; };
        lab::Both(c, sc, c.rng.u32(), [&] { reset(); return original(self, stream); },
                  [&] { reset(); return h2::impl::ZLNKOBJ_vf005(self, nullptr, stream); });
    }
}
