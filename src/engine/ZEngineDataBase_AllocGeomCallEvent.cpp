// ZEngineDataBase::AllocGeomCallEvent -- 0x004222A0 -- allocate and construct a "geometry call" event object (0x6A bytes) and register it with the engine.
//
//   uint32_t __thiscall ZEngineDataBase_AllocGeomCallEvent(ZEngineDataBase* this /*unused*/, uint32_t geomRef);        // RET 4; EAX = the event object (0 when the allocation failed)
//
// sys = g_pSysInterface (0x006A8C64, re-read before EVERY use below);  engine(sys) = [sys + 0x98]
// esi = engine0->+4 object's vf17 (slot 17 = +0x44, ONE stack arg 0x6A: allocate 0x6A bytes);  ECX = that object, EDX = its vtable pointer, EAX = sys at the call   -> naked thunk
// if (esi == 0) { h = [0x006A8C88]; if (h) h(); else INT3; }                        // the allocation-failure handler (g_pInt3Handler), result ignored; the code goes on after it
// if (esi != 0) {                                                                    // else: skip to the epilogue with esi = 0
//     esi[0x18] = 0;  esi[0x1C] = 0;  0x0042C240(esi + 0x2C)                         // thiscall, no args: constructs a 0x22-byte sub-object (result ignored)
//     esi[0] = 0x0063F508 (vtable), esi[4] = esi[0xC] = esi[8] = esi[0x10] = esi[0x20] = esi[0x24] = esi[0x66] (dword at a packed offset) = 0, esi[0x14] = 0.1f (0x3DCCCCCD)
//     sys1 = [0x6A8C64];  F = float at engine(sys1)+0xADC
//     t = ftol(F * [0x0063F4BC] (0.1f) * [0x0063BC20] (1024.0f))                      // x87: FLD, FMUL, FMUL, CALL __ftol (0x005A145C, truncating FISTP via the live control word)
//     L08 = &sys1[0x38] (a pointer);  L0C = t;                                       // frame slots: L08 doubles as the output
//     0x00422460(ECX = &L08, EDX = &sys1[0x38], stack arg = &L0C)                    // RET 4: [ECX] = [EDX] + [arg]  ->  L08 = sys1[0x38] + t   (the register EDX is an input)
//     esi[0x18] = L08                                                                // `cmp ebx,&L08; jz` never equal (frame slot vs object)
//     sys2 = [0x6A8C64]; F = engine(sys2)+0xADC;  F = (float)(F + 0.1f)                // FLD; FADD [0x63F4BC]; FSTP
//     sys3 = [0x6A8C64]; if !(FLD [0x0063B7E8] (1.0f); FCOMP float [engine(sys3)+0xADC] says "greater or unordered"): engine(sys3)+0xADC = 0 (dword)
//                                                                                    //   i.e. the field is reset to 0 when 1.0f <= field (test ah,0x41 / jp: taken only for C0=C3=0 or both set)
//     esi[0x1C] = 0 (`cmp ebp,&L10; jz` never equal);  esi[0x48] = esi[0x3C] = esi[0x30] = esi[0x28] = esi[0x52] = esi[0x56] = esi[0x5E] = esi[0x62] = 0
//     sys4 = [0x6A8C64];  0x0041C1D0(engine(sys4), esi)                              // thiscall RET 4: register the event in the engine
// }
// if (esi != 0) {
//     sys5 = [0x6A8C64]; if (&esi[0x18] != &sys5[0x38]) esi[0x18] = sys5[0x38];       // current time (the earlier sum is overwritten)
//     sys6 = [0x6A8C64];  esi[0x28] = 0x00424310(engine(sys6), geomRef);               // thiscall, 1 arg (GeomPtrToRef; writes EAX on every path)
//     sys7 = [0x6A8C64];  esi[0x48] = 0x00424310(engine(sys7), geomRef);
// }
// return esi;
//
// EAX AT THE RET: `mov eax,esi` (full): the object, or 0. The allocation virtual call (vf17) result IS esi: its class is a run-time object (engine+4, any class), a callee that returns without writing
// EAX hands back the EAX it was entered with = sys0, so the call goes through a naked thunk with ECX = object, EDX = vtable, EAX = sys0 exactly like the original (see ZEngineDataBase_AllocRootGroup).
// 0x00424310 -> 0x004283E0 -> 0x00428370 (read: every path writes EAX); 0x0041C1D0 / 0x0042C240 / the handler results are ignored (the EAX at the RET is esi).
// Frame: L08 = E+8, L0C = E+0xC, L10 = E+0x10 (E = ESP after the prologue; the SEH record follows at E+0x14): the 0x00422460 call gets ECX = &L08 (it writes one dword), the local array has spare room.
// Registers the lab cannot see: the original keeps EDI = 0 across the calls (callee-saved, relied on by the `mov [..],edi` stores) and ESI/EBX/EBP; 0x00422460 takes EDX as a register input;
// the SEH frame (push -1 / handler / fs:[0]) is not reproduced. The INT3 path: the original just continues after the INT3 (as does the naked helper).
// Verified in the function lab (tests/lab/ZEngineDataBase_AllocGeomCallEvent.cpp, FNLAB_PC=24/53/64). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; edx = edxv ; eax = eaxIn ; push a1 ; call fn     (virtual allocation method, ONE stack argument, RET 4; may hand EAX back untouched)
__declspec(naked) uint32_t __stdcall AllocGeomCallEvent_VCall1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    __asm {
        mov  ecx, [esp + 8]             // ecxv
        mov  eax, [esp + 12]            // eaxIn
        mov  edx, [esp + 16]            // edxv
        push dword ptr [esp + 20]       // a1
        call dword ptr [esp + 8]        // fn (shifted by the push)
        ret  20
    }
}
// ecx = ecxv ; edx = edxv ; push a1 ; call fn      (0x00422460: [ecx] = [edx] + [a1], RET 4)
__declspec(naked) void __stdcall AllocGeomCallEvent_Add(uintptr_t fn, uint32_t ecxv, uint32_t edxv, uint32_t a1) {
    __asm {
        mov  ecx, [esp + 8]             // ecxv
        mov  edx, [esp + 12]            // edxv
        push dword ptr [esp + 16]       // a1
        call dword ptr [esp + 8]        // fn (shifted by the push)
        ret  16
    }
}
// mov eax,h ; test eax,eax ; jz int3 ; call eax ; ret   /   int3 ; ret    (the original continues after both)
__declspec(naked) void __stdcall AllocGeomCallEvent_Handler(uint32_t h) {
    __asm {
        mov  eax, [esp + 4]
        test eax, eax
        jz   L_int3
        call eax
        ret  4
    L_int3:
        int  3
        ret  4
    }
}
// FLD float [f]; FMUL [0x0063F4BC]; FMUL [0x0063BC20]; CALL __ftol -> EAX
__declspec(noinline) uint32_t AllocGeomCallEvent_Ftol(const float* f) {
    __asm {
        mov  eax, f
        fld  dword ptr [eax]
        fmul dword ptr ds:[0x0063F4BC]
        fmul dword ptr ds:[0x0063BC20]
        mov  edx, 0x005A145C
        call edx
    }
}
// FLD float [f]; FADD [0x0063F4BC]; FSTP float [f]
__declspec(noinline) void AllocGeomCallEvent_AddK(float* f) {
    __asm {
        mov  eax, f
        fld  dword ptr [eax]
        fadd dword ptr ds:[0x0063F4BC]
        fstp dword ptr [eax]
    }
}
// FLD float [0x0063B7E8]; FCOMP float [f]; FNSTSW AX -> the status word
__declspec(noinline) uint32_t AllocGeomCallEvent_Cmp(const float* f) {
    __asm {
        mov  ecx, f
        fld  dword ptr ds:[0x0063B7E8]
        fcomp dword ptr [ecx]
        fnstsw ax
        movzx eax, ax
    }
}
// `test ah,0x41 ; jp`: taken when the number of set bits among (C0, C3) is even (greater or unordered); not taken for "less" and "equal"
inline bool AllocGeomCallEvent_Jp41(uint32_t sw) {
    const uint32_t b = ((sw >> 8) & 1u) ^ ((sw >> 14) & 1u);
    return b == 0;
}
} // namespace

uint32_t __fastcall ZEngineDataBase_AllocGeomCallEvent(void* /*self*/, void* /*edx*/, uint32_t geomRef) {
    uint32_t loc[8];                                 // loc[0] = L08 (E+8), loc[1] = L0C (E+0xC), loc[2] = L10 (E+0x10); the rest is spare room
    std::memset(loc, 0, sizeof loc);

    void* const sys0 = h2::gp(0x006A8C64);
    void* const engine0 = h2::rdp(sys0, 0x98);
    void* const a = h2::rdp(engine0, 4);
    const uint32_t vt = h2::rd<uint32_t>(a, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 0x44);
    uint8_t* esi = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(
        AllocGeomCallEvent_VCall1(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys0)), vt, 0x6Au)));
    if (esi == nullptr) AllocGeomCallEvent_Handler(h2::g<uint32_t>(0x006A8C88));
    loc[2] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(esi));

    if (esi != nullptr) {
        h2::wr<uint32_t>(esi, 0x18, 0u);
        h2::wr<uint32_t>(esi, 0x1C, 0u);
        h2::callThis<uint32_t>(0x0042C240, esi + 0x2C);
        h2::wr<uint32_t>(esi, 0x00, 0x0063F508u);
        h2::wr<uint32_t>(esi, 0x04, 0u);
        h2::wr<uint32_t>(esi, 0x0C, 0u);
        h2::wr<uint32_t>(esi, 0x08, 0u);
        h2::wr<uint32_t>(esi, 0x10, 0u);
        h2::wr<uint32_t>(esi, 0x20, 0u);
        h2::wr<uint32_t>(esi, 0x24, 0u);
        h2::wr<uint32_t>(esi, 0x66, 0u);
        h2::wr<uint32_t>(esi, 0x14, 0x3DCCCCCDu);
        void* const sys1 = h2::gp(0x006A8C64);
        void* const engine1 = h2::rdp(sys1, 0x98);
        const uint32_t timePtr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys1)) + 0x38u;     // add eax,0x38 (the address of the time field)
        const uint32_t t = AllocGeomCallEvent_Ftol(reinterpret_cast<const float*>(static_cast<uint8_t*>(engine1) + 0xADC));
        loc[0] = timePtr;
        loc[1] = t;
        AllocGeomCallEvent_Add(h2::resolveCall(0x00422460), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&loc[0])), loc[0], static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&loc[1])));
        h2::wr<uint32_t>(esi, 0x18, loc[0]);
        void* const sys2 = h2::gp(0x006A8C64);
        void* const engine2 = h2::rdp(sys2, 0x98);
        AllocGeomCallEvent_AddK(reinterpret_cast<float*>(static_cast<uint8_t*>(engine2) + 0xADC));
        void* const sys3 = h2::gp(0x006A8C64);
        void* const engine3 = h2::rdp(sys3, 0x98);
        const uint32_t sw = AllocGeomCallEvent_Cmp(reinterpret_cast<const float*>(static_cast<uint8_t*>(engine3) + 0xADC));
        if (!AllocGeomCallEvent_Jp41(sw)) h2::wr<uint32_t>(engine3, 0xADC, 0u);
        h2::wr<uint32_t>(esi, 0x1C, 0u);
        h2::wr<uint32_t>(esi, 0x48, 0u);
        h2::wr<uint32_t>(esi, 0x3C, 0u);
        h2::wr<uint32_t>(esi, 0x30, 0u);
        h2::wr<uint32_t>(esi, 0x28, 0u);
        h2::wr<uint32_t>(esi, 0x52, 0u);
        h2::wr<uint32_t>(esi, 0x56, 0u);
        h2::wr<uint32_t>(esi, 0x5E, 0u);
        h2::wr<uint32_t>(esi, 0x62, 0u);
        void* const sys4 = h2::gp(0x006A8C64);
        h2::callThis<uint32_t>(0x0041C1D0, h2::rdp(sys4, 0x98), esi);
    }

    if (esi != nullptr) {
        void* const sys5 = h2::gp(0x006A8C64);
        uint8_t* const timeField = static_cast<uint8_t*>(sys5) + 0x38;
        uint8_t* const objTime = esi + 0x18;
        if (objTime != timeField) h2::wr<uint32_t>(esi, 0x18, h2::rd<uint32_t>(timeField, 0));
        void* const sys6 = h2::gp(0x006A8C64);
        const uint32_t r1 = h2::callThis<uint32_t>(0x00424310, h2::rdp(sys6, 0x98), geomRef);
        h2::wr<uint32_t>(esi, 0x28, r1);
        void* const sys7 = h2::gp(0x006A8C64);
        const uint32_t r2 = h2::callThis<uint32_t>(0x00424310, h2::rdp(sys7, 0x98), geomRef);
        h2::wr<uint32_t>(esi, 0x48, r2);
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(esi));
}

} // namespace h2::impl
