// CCutSequenceList::FrameUpdate -- 0x00492DF0 (1,031 bytes) -- per-frame update of a running cut sequence: activate / deactivate the sequences whose start / end
// time has passed, run the event list up to the current time, then the "skip cut sequence" input handling and the end of the sequence.
//
//   uint32_t __thiscall CCutSequenceList_FrameUpdate(CCutSequenceList* this);          // plain RET, no stack arguments; EAX: see below
//
// if (byte[0xC8] == 0) return;                                                            // EAX = caller's EAX with AL = 0 (`mov al,[esi+0xC8]`)
// T = float((int)(((int64)(sys->0x38 - [0x104]) * 0x6400) >> 10) * 0.0009765625f)        // _allmul / _allshr (CRT, pure: computed inline), FILD / FMUL / FSTP float
// for (i = 0; i < [0x118]; ++i)   (count re-read after every pass)
//     if ((seq = GetSequence(i)) && (d = GetSequenceData(seq)) && flagsA[i] == 0 && d->f0 < T) { ActivateSequenceObjects(seq); flagsA[i] = 1; }   // flagsA = [0xBA], re-read
// for (i = 0; i < [0x118]; ++i)
//     if ((seq = GetSequence(i)) && (d = GetSequenceData(seq)) && flagsB[i] == 0 && d->f4 < T) { DeactivateSequenceObjects(seq, byte d[8]); flagsB[i] = 1; } // flagsB = [0xBE]
// while ((float)(int)[0x110] < T) {                                                       // event list LINKREFTAB at this+0xD4
//     if ([0x100]) { (*[0x100])->vf35(this+0x11C, this+0x138); [0x110] = ftol([0x108] + 1e6); [0x100] = list.vf31([0x100]);  // GetNextRefPtr
//                    if ([0x100] && *[0x100]) [0x110] = (*[0x100])->vf33(); }                                                  // GetFrameNr
//     else { RefRun r; list.vf18(&r); p = list.vf21(&r); [0x100] = p; [0x110] = ftol([0x108] + 1e5);                            // RunInitNxtRef / RunNxtRefPtr
//            if (p) [0x110] = *p ? (*p)->vf33() : ftol([0x108] + 1000); } }
// if (byte[0xC9]) CleanUp();
// end = !(T + 1.0 < [0x108])                                                              // x87: fcomp, `test ah,1`: BL = 1 unless less or unordered
// if (byte[0xC3] == 0) {
//     drop = sys->0x1704->vf14("DropCutSequence",0) || ..."DropCutSequence2" || ..."DropCutSequence3" || ..."DDropCutSequence"   // ZInputActions::CheckAction, AL
//     switch ([0xD0]) { 0: if (!drop) [0xD0] = 1;  1: if (drop) [0xD0] = 2;
//                       2: if (!drop) { geom = [0x6E]; geom->vf71([0xB2], RegisterZMsg("CutSequence_Cancel",0,file,0x724), GeomPtrToRef(geom)); goto tail; } }
// }
// if (!end) return;
// tail: 4 x sys->0x1704 MakeActionExclusiveOwnerOfNodes(name, 0) ("DropCutSequence", "...2", "...3", "OverrideMap");
//       geom->vf71([0xB2], word[0x7E], GeomPtrToRef(geom)); r = geom->vf70(word[0x7E], GeomPtrToRef(geom), 0); byte[0xC9] = 1; return r;
// The geom vtable pointer is read before each GeomPtrToRef call, the slot from it at the call, the receiver [0x6E] is re-read (as the original does).
//
// Callees (RET n read in each target's asm): 0x00491CF0 GetSequence (RET 4; xor eax,eax or the tail of GeomRefToPtr 0x00428470: all of EAX), 0x00491D80 GetSequenceData
// (RET 4, `mov eax,[esp+4]`), 0x00491E00 ActivateSequenceObjects (RET 4), 0x00492190 DeactivateSequenceObjects (RET 8; the bool is pushed as movzx'd dword),
// 0x00492C50 CleanUp (RET; EAX = its last vcall's result or the geom vtable pointer: never the caller's EAX), 0x00424310 GeomPtrToRef (RET 4, all of EAX on every path),
// 0x004206E0 RegisterZMsg (RET 0x10; ends `mov ax,bx`: the whole EAX it leaves is passed on as one dword, as the original pushes it), 0x00409570
// MakeActionExclusiveOwnerOfNodes (RET 8), 0x005A145C _ftol (called for real from the __asm blocks, exactly like the original: FLD / FADD / call).
// Virtual: LINKREFTAB slots 18 / 21 / 31 = 0x005AF310 / 0x005AF350 / 0x005AF2E0 (RET 4 each, same targets in LINKSORTREFTAB / LINKSORTTIMEPRIOREFTAB; 21 and 31 write all of EAX);
// ZInputActions slot 14 = 0x004092E0 CheckAction (RET 8, only AL tested); event slots 35 (Run, RET 8) and 33 (GetFrameNr, RET; its result is STORED in [0x110]: receiver is a
// loaded pointer, so it goes through a naked thunk with the original's EAX preloaded: the object pointer on the GetNextRefPtr path, the ftol result on the RunNxtRefPtr path);
// geom slots 70 / 71 (ZGEOM 0x0043E4A0 / 0x0043E460, RET 0xC).
//
// EAX AT THE RET (four ways out):
//   byte[0xC8] == 0                    : (entryEax & 0xFFFFFF00)                       (`entryEax`: the hook stub copies the caller's EAX into EDX)
//   byte[0xC3] != 0 and !end           : (X & 0xFFFF0000) | (x87 status word of the `T + 1.0 ? [0x108]` compare & 0xFF00) | byte[0xC3], X = CleanUp's EAX when byte[0xC9] != 0,
//                                        else the last value the event loop left in EAX (0, a ftol / GetFrameNr result, a pointer) or the last read of [0x118]
//   byte[0xC3] == 0 and !end           : [0xD0] == 0 or 1 -> 0; else [0xD0] - 2 (the switch's `sub` / `dec`s; also 0 for state 2 with drop)
//   tail                               : the result of geom->vf70, called with EAX preloaded = its GeomPtrToRef argument (a loaded-pointer receiver may leave EAX)
// The x87 status word is the live one: the compare runs as the same FLD / FADD / FCOMP / FNSTSW in __asm (condition bits and TOP; the exception byte is replaced by AL).
// Global read: 0x006A8C64 (g_pSysInterface, re-read before every use like the original); the string addresses in .data are passed by address only.
// PS2 twin (CCutSequenceList::FrameUpdate, high): same structure; field offsets, flag width (int on PS2, byte on PC) and the vtable slots of the geom calls differ (PS2 0x118 with
// three args = PC 0x11C, PS2 0x11C = PC 0x118); the PS2 has an extra PS2-only timing block. The asm was followed.
// Verified in the function lab (tests/lab/CCutSequenceList_FrameUpdate.cpp, three path-group blocks).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall method without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall CCSL_FU_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push a3 ; push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- three stack arguments (RET 0xC)
__declspec(naked) uint32_t __stdcall CCSL_FU_CallEax3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  edx, [esp + 16]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
inline uint32_t u(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline const void* pv(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
inline uintptr_t slotFn(const void* obj, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(pv(h2::rd<uint32_t>(obj, 0)), slot * 4u)); }

// FLD float [p] ; FADD float [k] ; call _ftol (0x005A145C)  -> EAX (low dword of the truncated 64-bit integer)
__declspec(noinline) uint32_t CCSL_FU_FtolAdd(const void* p, uintptr_t k) {
    uint32_t r;
    __asm {
        mov  ecx, p
        mov  edx, k
        fld  dword ptr [ecx]
        fadd dword ptr [edx]
        mov  eax, 5A145Ch
        call eax
        mov  r, eax
    }
    return r;
}
// FILD v ; FMUL float [0x0063B854] (0.0009765625) ; FSTP float
__declspec(noinline) float CCSL_FU_Time(int32_t v) {
    float t;
    __asm {
        fild dword ptr [v]
        fmul dword ptr ds:[63B854h]
        fstp dword ptr [t]
    }
    return t;
}
// FLD T ; FADD float [0x0063B7E8] (1.0) ; FCOMP float [p] ; FNSTSW AX  -> the status word
__declspec(noinline) uint32_t CCSL_FU_EndCompare(float t, const void* p) {
    uint32_t sw;
    __asm {
        mov    ecx, p
        fld    dword ptr [t]
        fadd   dword ptr ds:[63B7E8h]
        fcomp  dword ptr [ecx]
        fnstsw ax
        movzx  eax, ax
        mov    sw, eax
    }
    return sw;
}

const void* sysif() { return h2::gp(0x006A8C64); }
const void* inputActions() { return h2::rdp(sysif(), 0x1704); }
const void* engineDb() { return h2::rdp(sysif(), 0x98); }
} // namespace

uint32_t __fastcall CCutSequenceList_FrameUpdate(void* self, uint32_t entryEax) {
    uint8_t* const b = static_cast<uint8_t*>(self);
    if (h2::rd<uint8_t>(self, 0xC8) == 0) return entryEax & 0xFFFFFF00u;

    const int32_t dt = static_cast<int32_t>(h2::rd<uint32_t>(sysif(), 0x38) - h2::rd<uint32_t>(self, 0x104));
    const int32_t ticks = static_cast<int32_t>((static_cast<int64_t>(dt) * 0x6400) >> 10);
    const float T = CCSL_FU_Time(ticks);

    // sequences whose start time has passed
    uint32_t eax = h2::rd<uint32_t>(self, 0x118);
    if (static_cast<int32_t>(eax) > 0) {
        int32_t i = 0;
        do {
            const uint32_t seq = h2::callThis<uint32_t>(0x00491CF0, self, static_cast<uint32_t>(i));
            if (seq != 0) {
                const uint32_t d = h2::callThis<uint32_t>(0x00491D80, self, seq);
                if (d != 0 && h2::rd<uint8_t>(pv(h2::rd<uint32_t>(self, 0xBA)), static_cast<uint32_t>(i)) == 0 && h2::rd<float>(pv(d), 0) < T) {
                    h2::callThis<uint32_t>(0x00491E00, self, seq);
                    h2::wr<uint8_t>(const_cast<void*>(pv(h2::rd<uint32_t>(self, 0xBA))), static_cast<uint32_t>(i), 1);
                }
            }
            eax = h2::rd<uint32_t>(self, 0x118);
            ++i;
        } while (i < static_cast<int32_t>(eax));
    }
    // sequences whose end time has passed
    eax = h2::rd<uint32_t>(self, 0x118);
    if (static_cast<int32_t>(eax) > 0) {
        int32_t i = 0;
        do {
            const uint32_t seq = h2::callThis<uint32_t>(0x00491CF0, self, static_cast<uint32_t>(i));
            if (seq != 0) {
                const uint32_t d = h2::callThis<uint32_t>(0x00491D80, self, seq);
                if (d != 0 && h2::rd<uint8_t>(pv(h2::rd<uint32_t>(self, 0xBE)), static_cast<uint32_t>(i)) == 0 && h2::rd<float>(pv(d), 4) < T) {
                    h2::callThis<uint32_t>(0x00492190, self, seq, static_cast<uint32_t>(h2::rd<uint8_t>(pv(d), 8)));
                    h2::wr<uint8_t>(const_cast<void*>(pv(h2::rd<uint32_t>(self, 0xBE))), static_cast<uint32_t>(i), 1);
                }
            }
            eax = h2::rd<uint32_t>(self, 0x118);
            ++i;
        } while (i < static_cast<int32_t>(eax));
    }

    // run the event list up to the current time
    if (static_cast<double>(h2::rd<int32_t>(self, 0x110)) < static_cast<double>(T)) {
        const void* const list = b + 0xD4;
        do {
            const uint32_t cur = h2::rd<uint32_t>(self, 0x100);
            if (cur != 0) {
                const void* const ev = h2::rdp(pv(cur), 0);
                h2::vcall<uint32_t>(ev, 35, u(b + 0x11C), u(b + 0x138));
                const uint32_t t = CCSL_FU_FtolAdd(b + 0x108, 0x00648194);          // + 1000000.0
                const uint32_t next = h2::rd<uint32_t>(self, 0x100);
                h2::wr<uint32_t>(self, 0x110, t);
                const uint32_t r = h2::vcall<uint32_t>(list, 31, next);
                h2::wr<uint32_t>(self, 0x100, r);
                eax = r;
                if (r != 0) {
                    const uint32_t o = h2::rd<uint32_t>(pv(r), 0);
                    eax = o;
                    if (o != 0) {
                        eax = CCSL_FU_CallEax0(slotFn(pv(o), 33), o, o);
                        h2::wr<uint32_t>(self, 0x110, eax);
                    }
                }
            } else {
                uint32_t run[3];                                                     // RefRun: [esp+0x14] in the original, 12 bytes of room up to the return address
                h2::vcall<uint32_t>(list, 18, u(run));
                const uint32_t p = h2::vcall<uint32_t>(list, 21, u(run));
                h2::wr<uint32_t>(self, 0x100, p);
                const uint32_t t = CCSL_FU_FtolAdd(b + 0x108, 0x00647C14);          // + 100000.0
                h2::wr<uint32_t>(self, 0x110, t);
                eax = t;
                if (p != 0) {
                    const uint32_t o = h2::rd<uint32_t>(pv(p), 0);
                    if (o != 0) eax = CCSL_FU_CallEax0(slotFn(pv(o), 33), o, t);
                    else eax = CCSL_FU_FtolAdd(b + 0x108, 0x00640A60);               // + 1000.0
                    h2::wr<uint32_t>(self, 0x110, eax);
                }
            }
        } while (static_cast<double>(h2::rd<int32_t>(self, 0x110)) < static_cast<double>(T));
    }

    if (h2::rd<uint8_t>(self, 0xC9) != 0) eax = h2::callThis<uint32_t>(0x00492C50, self);
    const uint32_t sw = CCSL_FU_EndCompare(T, b + 0x108);
    const bool end = (sw & 0x100u) == 0;                                             // test ah,1 ; jnz: C0 clear

    bool tail = false;
    const uint8_t c3 = h2::rd<uint8_t>(self, 0xC3);
    if (c3 != 0) {
        eax = (eax & 0xFFFF0000u) | (sw & 0xFF00u) | c3;
    } else {
        bool drop = (h2::vcall<uint32_t>(inputActions(), 14, u(h2::gaddr(0x00688664)), 0u) & 0xFFu) != 0;
        if (!drop) drop = (h2::vcall<uint32_t>(inputActions(), 14, u(h2::gaddr(0x00688650)), 0u) & 0xFFu) != 0;
        if (!drop) drop = (h2::vcall<uint32_t>(inputActions(), 14, u(h2::gaddr(0x0068863C)), 0u) & 0xFFu) != 0;
        if (!drop) drop = (h2::vcall<uint32_t>(inputActions(), 14, u(h2::gaddr(0x00688628)), 0u) & 0xFFu) != 0;
        const uint32_t state = h2::rd<uint32_t>(self, 0xD0);
        if (state == 0) {
            eax = 0;
            if (!drop) h2::wr<uint32_t>(self, 0xD0, 1);
        } else if (state == 1) {
            eax = 0;
            if (drop) h2::wr<uint32_t>(self, 0xD0, 2);
        } else {
            eax = state - 2;
            if (state == 2 && !drop) {
                const void* const geom = h2::rdp(self, 0x6E);
                const uint32_t vt = h2::rd<uint32_t>(geom, 0);
                const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engineDb(), u(geom));
                const uint32_t msg = h2::callThis<uint32_t>(0x004206E0, engineDb(), u(h2::gaddr(0x006889B8)), 0u, u(h2::gaddr(0x006886C0)), 0x724u);
                const uint32_t b2 = h2::rd<uint32_t>(self, 0xB2);
                h2::callThis<uint32_t>(h2::rd<uint32_t>(pv(vt), 0x11C), h2::rdp(self, 0x6E), b2, msg, ref);
                tail = true;
            }
        }
    }
    if (!tail && !end) return eax;

    h2::callThis<uint32_t>(0x00409570, inputActions(), u(h2::gaddr(0x00688664)), 0u);
    h2::callThis<uint32_t>(0x00409570, inputActions(), u(h2::gaddr(0x00688650)), 0u);
    h2::callThis<uint32_t>(0x00409570, inputActions(), u(h2::gaddr(0x0068863C)), 0u);
    h2::callThis<uint32_t>(0x00409570, inputActions(), u(h2::gaddr(0x0068861C)), 0u);
    {
        const void* const geom = h2::rdp(self, 0x6E);
        const uint32_t vt = h2::rd<uint32_t>(geom, 0);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engineDb(), u(geom));
        const uint32_t w = h2::rd<uint16_t>(self, 0x7E);
        h2::callThis<uint32_t>(h2::rd<uint32_t>(pv(vt), 0x11C), h2::rdp(self, 0x6E), h2::rd<uint32_t>(self, 0xB2), w, ref);
    }
    uint32_t r;
    {
        const void* const geom = h2::rdp(self, 0x6E);
        const uint32_t vt = h2::rd<uint32_t>(geom, 0);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engineDb(), u(geom));
        const uint32_t w = h2::rd<uint16_t>(self, 0x7E);
        r = CCSL_FU_CallEax3(h2::rd<uint32_t>(pv(vt), 0x118), u(h2::rdp(self, 0x6E)), ref, w, ref, 0u);
    }
    h2::wr<uint8_t>(self, 0xC9, 1);
    return r;
}

} // namespace h2::impl
