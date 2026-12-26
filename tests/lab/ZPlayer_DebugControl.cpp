// Differential test: ZPlayer_DebugControl (0x0045F8A0, ZPlayer::DebugControl(), 1,028 bytes, plain RET, SEH frame + __chkstk, 0x18180-byte frame). Path-group blocks of
// the one address (docs/FNLAB.md, last section); tools/lab_run.py merges verdicts, cases and coverage:
//   _p1  byte this+0xB60 == 0: the "CheatMove" block (key true 85%: GeomRefToPtr null / not, camera vf159 AL 0 / 1, CheckSphereCollision AL 0 / 1 -> this.vf211), the
//        "ToggleDebugDisplay" block (both vf251 answers) and the display-off tail (handle 0 -> EAX 0; handle != 0 -> M.vf45, D.vf137(handle), handle = 0).
//   _p2  byte this+0xB60 != 0 (the key "CheatMove" always false here): the room-name loop (room list null, count 0..7, so the pad loop runs 6..0 times and is skipped
//        for 6 / 7 rooms; strrchr null / not), the owner room box (GetCen / vf35 / vf33 / x87 sum / GetSize) and the create (vf135, handle stored) / update (vf136) tail.
//        Every 50th iteration also runs the ORIGINAL ONLY through the `room = i < n ? rl[i] : 0` null branch (0x0045FAB8): the 0x005B28D0 mock shrinks the room count to 0
//        after the first room, the original then dereferences room 0 (page 0 cannot be mapped); a vectored handler gives that `mov edx,[ecx]` a mock vtable and skips it,
//        the next 0x005B28D0 sets the count to 2 so the loop ends. Not compared (ours would fault the same way at its own instruction): coverage of that one instruction only.
// Mocked direct callees (every E8 site except __chkstk 0x005A1750, which runs for real; RET n read in each callee's asm): 0x00424330 (RET 4), 0x005C5CC0 / 0x005C2BE0 / 0x005BB0F0 /
// 0x005B3060 / 0x005B28D0 / 0x005BF190 (plain RET), 0x0045C710 (RET 0x10), 0x0060ED20 (RET 4), 0x0060F090 (RET 0xC), 0x005BCC50 / 0x005BCC30 (RET 4), 0x005A0E90 strrchr (__cdecl).
// All are __fastcall mocks that log ECX except strrchr (cdecl; the real one never reads ECX: `or ecx,-1` is its first ECX use).
// Stack pointers (the frame differs between the two runs) are never logged as values: each is logged as a TAG = the order in which that address first appeared in the run,
// so the aliasing pattern (the same &v twice to PositionCollisionBox, &mat to CheckSphereCollision and vf211, &str to every MYSTR call...) is compared, plus a HASH of the bytes
// behind it. Every mock that receives an output buffer writes its whole room (COLI 0x70, hit 16, mat 36, MYSTR 0x80, cen / vec / size 12, mat84 36; the 0x18000 buffer sparsely
// plus its last 16 bytes) so the hashes downstream see what our code copied / computed.
// Naked mocks see the entry EAX: M.vf33 (returns its entry EAX = sys half of the time), Y.vf18 (entry EAX = Y's vtable, idem), D.vf136 / D.vf137 (entry EAX = the handle, idem),
// D.vf135 (logs whether its entry EAX equals its first argument &mat84, returns a random full EAX). EAX is compared in full.
// Global fixture: g_pSysInterface (0x006A8C64) -> lab::SysIf, declared in BOTH blocks; sys+0x1704 = K, +0x170C = M, +0x18A0 -> X, X+0x1C = Y, engine+0xAD8 = D.
// Run at FNLAB_PC=24 / 53 / 64 (two x87 sequences, executed as the original's instructions in __asm).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZPlayer_DebugControl.cpp"

namespace {
typedef uint32_t(__thiscall* DcFn)(void*);
const DcFn kOriginal = (DcFn)0x0045F8A0;

// ---- stack pointer tags
const void* g_tags[64];
int g_ntags = 0;
void ResetTags() { g_ntags = 0; }
uint32_t Tag(const void* p) {
    for (int i = 0; i < g_ntags; ++i) if (g_tags[i] == p) return 0x7A600000u | (uint32_t)i;
    if (g_ntags < 64) { g_tags[g_ntags] = p; return 0x7A600000u | (uint32_t)g_ntags++; }
    return 0x7A60FFFFu;
}
uint32_t Hash(const void* p, int n) {
    uint32_t h = 2166136261u;
    for (int i = 0; i < n; i += 4) { uint32_t w; memcpy(&w, static_cast<const uint8_t*>(p) + i, 4); h = (h ^ w) * 16777619u; }
    return h;
}
void FillF(void* p, int nFloats) {
    for (int i = 0; i < nFloats; ++i) { const uint32_t f = lab::specialF32(lab::g_env.ret); memcpy(static_cast<uint8_t*>(p) + 4 * i, &f, 4); }
}
void FillD(void* p, int nDwords) {
    for (int i = 0; i < nDwords; ++i) { const uint32_t f = lab::ret32(); memcpy(static_cast<uint8_t*>(p) + 4 * i, &f, 4); }
}
uint32_t RetAl(uint32_t bit) { return (lab::ret32() & 0xFFFFFF00u) | (bit & 1u); }

// ---- knobs per block / fixtures the mocks hand out
int g_pCheat = 0;                       // percent: K.vf14("CheatMove") is true
uint8_t* g_cam = nullptr;
uint8_t* g_list = nullptr;
uint8_t* g_owner = nullptr;
uint8_t* g_pa = nullptr;
uint8_t* g_pb = nullptr;
uint8_t* g_strblk = nullptr;
volatile bool g_vehMode = false;
int g_vehStep = 0;
volatile long g_vehHits = 0;
void* g_nullRoomVt = nullptr;

// ---- direct callees
uint32_t __fastcall M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330u, self, ref);
    return (lab::ret32() % 7u == 0u) ? 0u : (uint32_t)(uintptr_t)g_cam;
}
uint32_t __fastcall M5C5CC0(void* self, void*) { lab::rec(0x005C5CC0u, nullptr, Tag(self)); FillD(self, 0x70 / 4); return lab::ret32(); }
uint32_t __fastcall M5C2BE0(void* self, void*) { lab::rec(0x005C2BE0u, nullptr, Tag(self)); FillF(self, 9); return lab::ret32(); }
uint32_t __fastcall M45C710(void* self, void*, uint32_t box, uint32_t z, void* p1, void* p2) {
    lab::rec(0x0045C710u, self, box, z, Tag(p1), Tag(p2), Hash(p1, 12));
    FillF(p1, 3);
    return lab::ret32();
}
uint32_t __fastcall M60F090(void* self, void*, const void* m, const void* p, uint32_t r) {
    lab::rec(0x0060F090u, self, Tag(m), Hash(m, 36), Tag(p), Hash(p, 12), r);
    return RetAl(lab::ret32() & 1u);
}
uint32_t __fastcall M5BB0F0(void* self, void*) {
    lab::rec(0x005BB0F0u, self);
    return (lab::ret32() % 8u == 0u && !g_vehMode) ? 0u : (uint32_t)(uintptr_t)g_list;
}
uint32_t __fastcall M5B3060(void* self, void*) { lab::rec(0x005B3060u, nullptr, Tag(self), Hash(self, 16)); return (uint32_t)(uintptr_t)g_strblk; }
uint32_t __cdecl M5A0E90(uint32_t p, uint32_t ch) {
    lab::rec(0x005A0E90u, nullptr, p, ch);
    return (lab::ret32() & 1u) ? 0u : p + 3u;
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0u, nullptr, Tag(self), Hash(self, 16));
    if (g_vehMode) {                                    // original-only run through the null-room branch (see the header)
        if (g_vehStep == 0) g_list[0x1C] = 0;
        else if (g_vehStep == 1) g_list[0x1C] = 2;
        ++g_vehStep;
    }
    return lab::ret32();
}
uint32_t __fastcall M5BF190(void* self, void*) { lab::rec(0x005BF190u, self); return (uint32_t)(uintptr_t)g_owner; }
uint32_t __fastcall M5BCC50(void* self, void*, void* p) { lab::rec(0x005BCC50u, self, Tag(p)); FillF(p, 3); return lab::ret32(); }
uint32_t __fastcall M5BCC30(void* self, void*, void* p) { lab::rec(0x005BCC30u, self, Tag(p)); FillF(p, 3); return lab::ret32(); }

// ---- virtual slots
uint32_t __fastcall V9(void* self, void*) { lab::rec(9, self); return (uint32_t)(uintptr_t)((lab::ret32() & 1u) ? g_pa : g_pb); }
uint32_t __fastcall V211(void* self, void*, const void* m, const void* h) { lab::rec(211, self, Tag(m), Hash(m, 36), Tag(h), Hash(h, 12)); return lab::ret32(); }
uint32_t __fastcall K14(void* self, void*, uint32_t name, uint32_t z) {
    lab::rec(14, self, name, z);
    const uint32_t r = lab::ret32();
    const uint32_t bit = (name == 0x00686394u) ? ((int)(r % 100u) < g_pCheat ? 1u : 0u) : (r & 1u);
    return RetAl(bit);
}
uint32_t __fastcall C34(void* self, void*, const void* p) { lab::rec(34, self, Tag(p), Hash(p, 0x70)); return lab::ret32(); }
uint32_t __fastcall C159(void* self, void*, void* p, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(159, self, Tag(p), a, b, d);
    FillF(p, 4);
    return RetAl(lab::ret32() % 5u != 0u ? 1u : 0u);
}
uint32_t __fastcall R35(void* self, void*, void* p) { lab::rec(35, self, Tag(p), Hash(p, 12)); FillF(p, 3); return lab::ret32(); }
uint32_t __fastcall R33(void* self, void*, void* m, void* vv) { lab::rec(33, self, Tag(m), Tag(vv)); FillF(m, 9); FillF(vv, 3); return lab::ret32(); }
uint32_t __fastcall Room113(void* self, void*, void* out, uint32_t z) {
    lab::rec(113, self, Tag(out), z);
    memset(out, (int)(lab::ret32() & 0xFF), 0x80);
    FillD(out, 4);
    FillD(static_cast<uint8_t*>(out) + 0x7C, 1);
    return lab::ret32();
}

// naked mocks: H(self, entryEax, args...) behind a __thiscall shape with N stack args
uint32_t __cdecl H33(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(0x3300, self, a, eaxIn);
    return (lab::ret32() & 1u) ? eaxIn : lab::ret32();
}
__declspec(naked) void N33() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H33
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H18(void* self, uint32_t eaxIn, void* buf, uint32_t size) {
    lab::rec(18, self, Tag(buf), size, eaxIn);
    uint8_t* b = static_cast<uint8_t*>(buf);
    for (uint32_t o = 0; o + 4 <= size; o += 0x2000) { const uint32_t w = lab::ret32(); memcpy(b + o, &w, 4); }
    for (uint32_t o = size - 16; o + 4 <= size; o += 4) { const uint32_t w = lab::ret32(); memcpy(b + o, &w, 4); }
    return (lab::ret32() & 1u) ? eaxIn : lab::ret32();
}
__declspec(naked) void N18() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H18
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl H135(void* self, uint32_t eaxIn, const void* m, const void* c, const void* s, uint32_t col, uint32_t z) {
    lab::rec(135, self, eaxIn == (uint32_t)(uintptr_t)m ? 1u : 0u, Tag(m), Hash(m, 36), Tag(c), Hash(c, 12), Tag(s), Hash(s, 12), col, z);
    return lab::ret32();
}
__declspec(naked) void N135() {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push eax
        push ecx
        call H135
        add  esp, 28
        ret  20
    }
}
uint32_t __cdecl H136(void* self, uint32_t eaxIn, uint32_t h, const void* m, const void* c, const void* s, uint32_t col, uint32_t z) {
    lab::rec(136, self, eaxIn, h, Tag(m), Hash(m, 36), Tag(c), Hash(c, 12), Tag(s), Hash(s, 12), col, z);
    return (lab::ret32() & 1u) ? eaxIn : lab::ret32();
}
__declspec(naked) void N136() {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push eax
        push ecx
        call H136
        add  esp, 32
        ret  24
    }
}
uint32_t __cdecl H137(void* self, uint32_t eaxIn, uint32_t h) {
    lab::rec(137, self, eaxIn, h);
    return (lab::ret32() & 1u) ? eaxIn : lab::ret32();
}
__declspec(naked) void N137() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H137
        add  esp, 12
        ret  4
    }
}

LONG CALLBACK NullRoomVeh(EXCEPTION_POINTERS* e) {
    if (!g_vehMode || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT* x = e->ContextRecord;
    if (x->Eip != 0x0045FABAu || x->Ecx != 0u) return EXCEPTION_CONTINUE_SEARCH;
    x->Edx = (DWORD)(uintptr_t)g_nullRoomVt;           // `mov edx,[ecx]` (8B 11) with ECX = 0: give it the room mock vtable and step over it
    x->Eip += 2;
    ++g_vehHits;
    return EXCEPTION_CONTINUE_EXECUTION;
}

void DcRun(lab::Ctx& c, bool displayOn, int iterations) {
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005C5CC0, (void*)&M5C5CC0);
    cm.mock(0x005C2BE0, (void*)&M5C2BE0);
    cm.mock(0x0045C710, (void*)&M45C710);
    cm.mock(0x0060ED20, (void*)&lab::MockU32<0x0060ED20, uint32_t>::fn);
    cm.mock(0x0060F090, (void*)&M60F090);
    cm.mock(0x005BB0F0, (void*)&M5BB0F0);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005A0E90, (void*)&M5A0E90);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.mock(0x005BF190, (void*)&M5BF190);
    cm.mock(0x005BCC50, (void*)&M5BCC50);
    cm.mock(0x005BCC30, (void*)&M5BCC30);
    cm.sites({0x0045F904, 0x0045F91A, 0x0045F98B, 0x0045F9D0, 0x0045F9D9, 0x0045F9F4, 0x0045FA90, 0x0045FAE0, 0x0045FAE6, 0x0045FAF9, 0x0045FB20, 0x0045FB60,
              0x0045FB6F, 0x0045FBD1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);

    lab::MockVT vtSelf, vtK, vtM, vtY, vtD, vtCam, vtRoom, vtOwner;
    vtSelf.set(9, (void*)&V9);
    vtSelf.set(211, (void*)&V211);
    vtSelf.set(251, (void*)&lab::MockBool<251, uint32_t>::fn);
    vtSelf.set(339, (void*)&lab::MockU32<339, uint32_t>::fn);
    vtK.set(14, (void*)&K14);
    vtM.set(33, (void*)&N33);
    vtM.set(45, (void*)&lab::MockU32<45>::fn);
    vtY.set(18, (void*)&N18);
    vtY.set(19, (void*)&lab::MockU32<19, uint32_t>::fn);
    vtD.set(135, (void*)&N135);
    vtD.set(136, (void*)&N136);
    vtD.set(137, (void*)&N137);
    vtCam.set(34, (void*)&C34);
    vtCam.set(159, (void*)&C159);
    vtRoom.set(113, (void*)&Room113);
    vtOwner.set(33, (void*)&R33);
    vtOwner.set(35, (void*)&R35);
    g_nullRoomVt = vtRoom.slot;

    alignas(16) static uint8_t self[0xC00];
    alignas(16) static uint8_t K[0x20], M[0x20], X[0x40], Y[0x20], D[0x20], cam[0x20], list[0x40], rooms[7][0x10], owner[0x20], pa[0x20], pb[0x20], strblk[0x20];
    g_cam = cam; g_list = list; g_owner = owner; g_pa = pa; g_pb = pb; g_strblk = strblk;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(K, sizeof K); sc.add(M, sizeof M); sc.add(X, sizeof X); sc.add(Y, sizeof Y); sc.add(D, sizeof D);
    sc.add(cam, sizeof cam); sc.add(list, sizeof list); sc.add(rooms, sizeof rooms); sc.add(owner, sizeof owner);
    sc.add(pa, sizeof pa); sc.add(pb, sizeof pb); sc.add(strblk, sizeof strblk);
    sys.declare(sc);
    g_pCheat = displayOn ? 0 : 85;
    PVOID veh = displayOn ? AddVectoredExceptionHandler(1, NullRoomVeh) : nullptr;

    auto setup = [&](uint32_t count) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, K, sizeof K); lab::fill(c.rng, M, sizeof M); lab::fill(c.rng, X, sizeof X); lab::fill(c.rng, Y, sizeof Y); lab::fill(c.rng, D, sizeof D);
        lab::fill(c.rng, cam, sizeof cam); lab::fill(c.rng, list, sizeof list); lab::fill(c.rng, rooms, sizeof rooms); lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, pa, sizeof pa); lab::fill(c.rng, pb, sizeof pb); lab::fill(c.rng, strblk, sizeof strblk);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x1704, K);
        lab::putp(sys.blk, 0x170C, M);
        lab::putp(sys.blk, 0x18A0, X);
        lab::putp(X, 0x1C, Y);
        lab::putp(sys.engine, 0xAD8, D);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(K, 0, vtK.slot); lab::putp(M, 0, vtM.slot); lab::putp(Y, 0, vtY.slot); lab::putp(D, 0, vtD.slot);
        lab::putp(cam, 0, vtCam.slot); lab::putp(owner, 0, vtOwner.slot);
        for (int k = 0; k < 7; ++k) { lab::putp(rooms[k], 0, vtRoom.slot); lab::putp(list, 4 * k, rooms[(k + (int)c.rng.below(3)) % 7]); }
        list[0x1C] = (uint8_t)count;
        self[0xB60] = displayOn ? (uint8_t)(c.rng.below(2) ? 1u : (c.rng.u32() | 1u)) : 0u;
        if (c.rng.below(2)) lab::put32(self, 0xB5C, 0);
        else if (lab::get32(self, 0xB5C) == 0) lab::put32(self, 0xB5C, 1);
    };
    for (int i = 0; i < iterations; ++i) {
        const uint32_t pick = c.rng.below(16);
        const uint32_t count = pick < 2 ? 0u : (pick < 10 ? 1u + c.rng.below(5) : 6u + (pick & 1u));   // 0, 1..5 (pad loop), 6 / 7 (no pad)
        setup(count);
        lab::Both(c, sc, c.rng.u32(), [&] { ResetTags(); return kOriginal(self); },
                  [&] { ResetTags(); return h2::impl::ZPlayer_DebugControl(self, nullptr); });
        if (displayOn && (i % 50) == 7) {               // original only: the null-room branch (header)
            setup(3);
            self[0xB60] = 1;
            const long before = g_vehHits;
            lab::g_env.reset(c.rng.u32());
            ResetTags();
            g_vehStep = 0;
            g_vehMode = true;
            lab::Orig(c, [&] { return kOriginal(self); });
            g_vehMode = false;
            if (g_vehHits != before + 1) c.fail("null-room run: the vectored handler fired %ld times (expected 1)", g_vehHits - before);
        }
    }
    if (veh) RemoveVectoredExceptionHandler(veh);
}
} // namespace

LAB_TEST(0x0045F8A0, 1028, ZPlayer_DebugControl_p1) { DcRun(c, false, 2000); }
LAB_TEST(0x0045F8A0, 1028, ZPlayer_DebugControl_p2) { DcRun(c, true, 2000); }
