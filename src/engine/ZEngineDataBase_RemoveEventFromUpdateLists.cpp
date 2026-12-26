// ZEngineDataBase::RemoveEventFromUpdateLists -- 0x00422AC0 -- take an event out of the database's update lists (flags select which), resolving its handle through g_pSysMem first.
//
//   uint32_t __thiscall ZEngineDataBase_RemoveEventFromUpdateLists(ZEngineDataBase* this, ZEventBase* ev, uint32_t flags);   // RET 8; EAX: see below (`entryEax` on one path)
//
// if (flags & 0x10) { this->0xC4.vf1(ev); flags &= ~0x10; }                        // `mov ecx,[edi+0xC4]; mov eax,[ecx]; push esi; call [eax+4]`, RET 4
// if (ev != 0) {
//     mem = [0x006A8C58];                                                          // g_pSysMem (global POINTER, used unchecked)
//     r = mem.vf7(ev);                                                             // `call [edx+0x1C]`, RET 4
//     if (r != 0) ev = 0;
//     else {
//         mem = [0x006A8C58];                                                      // re-read
//         fn = mem->8;                                                             // a FUNCTION POINTER stored in the object
//         if (fn != 0 && mem->0xC <= ev && ev < mem->0x10) ev = fn(/*ECX=*/ev);    // `mov ecx,esi; call eax`, no stack arguments (unsigned compares)
//         else { if (ev[-1] == 0) mem.vf41(ev);  ev = ev[-1] (dword at ev-4, re-read); }     // `call [eax+0xA4]`, RET 4, only when the first load was 0
//     }
// }
// if (flags & 8) { 0x0041BC00(this + 0xC8, ev); flags &= ~8; }                     // __thiscall (ECX = this+0xC8), 1 stack argument, RET 4
// flags &= 0x40;  p = this + 0x44;
// while (flags != 0) { if (flags & 1) { (*p).vf15(ev); }  flags >>= 1; p += 4; }   // `mov ecx,[edi]; mov edx,[ecx]; push esi; call [edx+0x3C]`, RET 4 (only the 7th round can call)
//
// EAX AT THE RET (callee-EAX + entry-EAX): the EAX of the LAST instruction that wrote it, tracked exactly: `entryEax` (the caller's EAX) when no call ran at all; otherwise after each step
// the result of the call that ran last (vf1 -> vf7 -> fn(ev) or [ev-4] / vf41 -> 0x0041BC00 -> vf15), with the loads the original makes in between: `mov eax,[ecx]` (the vtable pointer) before
// vf1 / vf41, `mov eax,[ecx+8]` (the function pointer) before fn, `mov eax,[esi-4]` before vf41. Every call goes through a naked thunk that preloads EAX with that tracked value (and ECX, EDX as
// the original has them), because every callee here is a virtual method / function pointer of an unknown class that may return without writing EAX. The lab mocks are naked pass-throughs.
// Arities are read from the call sites (1 push each, none for `call eax`). EDX at the calls that do not load it (vf1, vf41, 0x41BC00) is the caller's/previous call's: unspecified; 0 is passed.
// Global reads: 0x006A8C58 twice (pointer; the test gives it a mock block). Verified in the function lab (tests/lab/ZEngineDataBase_RemoveEventFromUpdateLists.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; edx = edxv ; eax = eaxIn ; push a1 ; call fn      (__thiscall virtual method with ONE stack argument, RET 4; may hand EAX back untouched)
__declspec(naked) uint32_t __stdcall RemoveEvent_VCall1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    __asm {
        push dword ptr [esp + 20]       // a1
        mov  ecx, [esp + 12]            // ecxv
        mov  edx, [esp + 20]            // edxv
        mov  eax, [esp + 16]            // eaxIn
        call dword ptr [esp + 8]        // fn
        ret  20
    }
}
// ecx = ecxv ; eax = eaxIn ; push a1 ; call fn      (original __thiscall callee with ONE stack argument, RET 4)
__declspec(naked) uint32_t __stdcall RemoveEvent_Call1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// ecx = ecxv ; eax = eaxIn ; call fn      (function pointer called with ECX only, no stack arguments, RET 0)
__declspec(naked) uint32_t __stdcall RemoveEvent_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* ptr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
uint32_t slotFn(uint32_t vt, unsigned byteOff) { return h2::rd<uint32_t>(ptr(vt), byteOff); }
} // namespace

uint32_t __fastcall ZEngineDataBase_RemoveEventFromUpdateLists(void* self, uint32_t entryEax, uint32_t ev, uint32_t flags) {
    uint32_t eax = entryEax;
    uint32_t esi = ev;
    uint32_t ebx = flags;
    if ((ebx & 0x10u) != 0) {
        void* const obj = h2::rdp(self, 0xC4);
        const uint32_t vt = h2::rd<uint32_t>(obj, 0);
        eax = RemoveEvent_VCall1(slotFn(vt, 4), bits(obj), vt, 0u, esi);
        ebx &= 0xFFFFFFEFu;
    }
    if (esi != 0) {
        void* mem = h2::gp(0x006A8C58);
        uint32_t vt = h2::rd<uint32_t>(mem, 0);
        eax = RemoveEvent_VCall1(slotFn(vt, 0x1C), bits(mem), eax, vt, esi);
        if (eax != 0) {
            esi = 0;
        } else {
            mem = h2::gp(0x006A8C58);
            eax = h2::rd<uint32_t>(mem, 8);
            if (eax != 0 && !(h2::rd<uint32_t>(mem, 0xC) > esi) && esi < h2::rd<uint32_t>(mem, 0x10)) {
                eax = RemoveEvent_Call0(eax, esi, eax);
                esi = eax;
            } else {
                eax = h2::rd<uint32_t>(ptr(esi - 4u), 0);
                if (eax == 0) {
                    vt = h2::rd<uint32_t>(mem, 0);
                    eax = RemoveEvent_VCall1(slotFn(vt, 0xA4), bits(mem), vt, 0u, esi);
                }
                esi = h2::rd<uint32_t>(ptr(esi - 4u), 0);
            }
        }
    }
    if ((ebx & 8u) != 0) {
        ebx &= 0xFFFFFFF7u;
        eax = RemoveEvent_Call1(h2::resolveCall(0x0041BC00), bits(static_cast<uint8_t*>(self) + 0xC8), eax, esi);
    }
    ebx &= 0x40u;
    if (ebx != 0) {
        uint8_t* edi = static_cast<uint8_t*>(self) + 0x44;
        do {
            if ((ebx & 1u) != 0) {
                void* const obj = h2::rdp(edi, 0);
                const uint32_t vt = h2::rd<uint32_t>(obj, 0);
                eax = RemoveEvent_VCall1(slotFn(vt, 0x3C), bits(obj), eax, vt, esi);
            }
            ebx >>= 1;
            edi += 4;
        } while (ebx != 0);
    }
    return eax;
}

} // namespace h2::impl
