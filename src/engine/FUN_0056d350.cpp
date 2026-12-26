// FUN_0056d350 -- 0x0056D350 -- levelcontrol_if.cpp (module guess from the tracked row before it, 0x0056D260): a script-interface call method
// (referenced only as an immediate at 0x0056CCD9, the registration list of CLevelControl_if; no direct caller). Input parameter 0 names an object;
// when it exists and its slot 115 answers message 0x2007D0 with AL != 0, output parameter 0 becomes {vf337() == 0 ? 1 : 0, type 1}; otherwise {0, type 1}.
// Same family as FUN_0056e590 / FUN_0056e330 (written by hand, following that model).
//
//   uint32_t __stdcall FUN_0056d350(OpaqueCallParameters_t* p);        // RET 4; ECX and EDX are NOT read (ECX is written before any read)
//
//   p+4 -> input list, p+8 -> output list; a list = { holder** at +0, first index at +4, count at +8 }; records are 8 bytes { dword value, type byte at +4 }
//   at [[holder]] + first * 8. elem0(list) = (count != 0) ? &records[first] : (hook(), (record*)p)    hook = [0x006A8C88] (null-handler; INT3 when null)
//   e = elem0(in);  if (e.type != 0 && e.type != 1) hook();  obj = 0x00424330([[0x006A8C64]+0x98], e.value)   // thiscall RET 4 (thunk -> 0x00428470,
//                                                                                                                 // writes EAX on every path)
//   if (obj && (uint8_t)obj->vf115(0x2007D0)) {                       // +0x1CC, pops 1 (every vtable that has the slot)
//       o = elem0(out);  r = obj->vf337();                            // +0x544, pops 0 (ZActor 0x006475F0 family: the only classes with slot 337)
//       type check of o (hook);  o.value = (r == 0);  o.type = 1;
//   } else { o = elem0(out); type check of o (hook); o.type = 1; o.value = 0; }
//
// EAX AT THE RET (all of it modelled): on the vf337 path (r & 0xFFFFFF00) | o.type, or the type-check hook's result; on the other path the last element
// fetch's EAX (the base dword of the record array, or the fetch hook's result) with AL = the type byte, or the type-check hook's result.
// vf337's result reaches EAX: it is called through a naked thunk that enters it with the original's EAX (the out-element fetch's EAX) and EDX (= the
// vtable), callee-EAX rule. vf115 is entered the same way (EAX = obj, EDX = its vtable) although only its AL is tested.
// The hook is called through a naked thunk with EAX = its own address like the original's `mov eax,[0x6A8C88] ; call eax`; its EAX result is kept.
// With a null hook the original executes INT3 (0x0056D37D, 0x0056D398, 0x0056D3ED, 0x0056D422, 0x0056D455, 0x0056D47D); after a resumed trap EAX = 0 and
// the record pointer is 0 (`mov esi,eax` / `mov edi,eax` in the unreached bytes after 0x0056D37D / 0x0056D3ED / 0x0056D455): written as __debugbreak()
// and a null record (not driven: cov_waiver).
// Verified in the function lab (tests/lab/FUN_0056d350.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// the null-handler hook, entered like the original (EAX = the hook's address, no argument, plain RET); returns its EAX
__declspec(naked) uint32_t __fastcall FUN_0056d350_CallHook(uint32_t /*hook*/) {
    __asm {
        mov  eax, ecx
        call eax
        ret
    }
}

// slot 115 (+0x1CC) of obj with one argument, entered like the original: ECX = EAX = obj, EDX = its vtable
__declspec(naked) uint32_t __fastcall FUN_0056d350_Vf115(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  eax, ecx
        push edx
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 1CCh]
        ret
    }
}

// slot 337 (+0x544) of obj, no argument, entered like the original: ECX = obj, EDX = its vtable, EAX = the given entry EAX
__declspec(naked) uint32_t __fastcall FUN_0056d350_Vf337(void* /*obj*/, uint32_t /*entryEax*/) {
    __asm {
        mov  eax, edx
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 544h]
        ret
    }
}

// hook() or INT3 when it is null; returns the EAX the original has afterwards
uint32_t FUN_0056d350_Hook() {
    const uint32_t hook = h2::g<uint32_t>(0x006A8C88);
    if (hook != 0u) return FUN_0056d350_CallHook(hook);
    __debugbreak();
    return 0u;
}

// element 0 of the list at [p+off]; eax = the EAX the original has afterwards
uint8_t* FUN_0056d350_Elem0(void* p, uint32_t off, uint32_t& eax) {
    void* list = h2::rdp(p, off);
    if (h2::rd<uint32_t>(list, 8) != 0u) {
        const uint32_t first = h2::rd<uint32_t>(list, 4);
        const uint32_t base = h2::rd<uint32_t>(h2::rdp(list, 0), 0);
        eax = base;
        return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(base + first * 8u));
    }
    const uint32_t hook = h2::g<uint32_t>(0x006A8C88);
    if (hook != 0u) { eax = FUN_0056d350_CallHook(hook); return static_cast<uint8_t*>(p); }
    __debugbreak();
    eax = 0u;
    return nullptr;
}

// the type check of a scalar parameter (type byte 0 or 1): `mov al,[rec+4]`, hook on a mismatch
void FUN_0056d350_Check(const uint8_t* rec, uint32_t& eax) {
    const uint8_t t = h2::rd<uint8_t>(rec, 4);
    eax = (eax & 0xFFFFFF00u) | t;
    if (t != 0u && t != 1u) eax = FUN_0056d350_Hook();
}
} // namespace

uint32_t __fastcall FUN_0056d350(void* /*ecx*/, void* /*edx*/, void* p) {
    uint32_t eax = 0u;
    uint8_t* in = FUN_0056d350_Elem0(p, 4, eax);
    FUN_0056d350_Check(in, eax);
    void* obj = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), h2::rd<uint32_t>(in, 0));
    if (obj != nullptr && (FUN_0056d350_Vf115(obj, 0x002007D0u) & 0xFFu) != 0u) {
        uint8_t* out = FUN_0056d350_Elem0(p, 8, eax);
        const uint32_t r = FUN_0056d350_Vf337(obj, eax);
        eax = r;
        FUN_0056d350_Check(out, eax);
        h2::wr<uint32_t>(out, 0, r == 0u ? 1u : 0u);
        h2::wr<uint8_t>(out, 4, 1);
        return eax;
    }
    uint8_t* out = FUN_0056d350_Elem0(p, 8, eax);
    FUN_0056d350_Check(out, eax);
    h2::wr<uint8_t>(out, 4, 1);
    h2::wr<uint32_t>(out, 0, 0u);
    return eax;
}

} // namespace h2::impl
