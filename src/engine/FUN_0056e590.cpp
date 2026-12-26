// FUN_0056e590 -- 0x0056E590 -- levelcontrol_if.cpp (module guess from the tracked row before it, 0x0056DED0): a script-interface call method
// (referenced only as an immediate at 0x0056CDD6, the registration list of CLevelControl_if; no direct caller). It answers a yes/no query about the
// object named by input parameter 0: output parameter 0 is first set to {0, type 1}; when the object exists, its slot 115 (message 0x2003E8)
// answers non-zero (AL) and its byte at +0x1162 is set, output parameter 0 becomes {1, type 1}.
// A sibling of FUN_0056e330 (the same 300 bytes except the field offset 0x1162 and the branch targets / call rel32); written by hand from that model.
//
//   uint32_t __stdcall FUN_0056e590(OpaqueCallParameters_t* p);        // RET 4; ECX and EDX are NOT read (ECX is written before any read)
//
//   p+4 -> input list, p+8 -> output list; a list = { holder** at +0, first index at +4, count at +8 }; records are 8 bytes { dword value, type byte at +4 }
//   at [[holder]] + first * 8. elem0(list) = (count != 0) ? &records[first] : (hook(), (record*)p)    hook = [0x006A8C88] (null-handler; INT3 when null)
//   o = elem0(out); if (o.type != 0 && o.type != 1) hook();  o.type = 1; o.value = 0
//   e = elem0(in);  if (e.type != 0 && e.type != 1) hook();  obj = 0x00424330([[0x006A8C64]+0x98], e.value)      // thiscall, RET 4, writes EAX on every path
//   if (obj && (uint8_t)obj->vf115(0x2003E8) && obj[+0x1162]) { o = elem0(out); type check; o.type = 1; o.value = 1 }
//
// EAX AT THE RET (all of it modelled, the original leaves call / load leftovers): 0 when obj is null; the vf115 result when its AL is 0; that result
// with AL = 0 (the field byte) when the field is 0; otherwise the last element fetch's EAX (the base dword of the record array, or the hook's
// result) with AL = the type byte, or the type-check hook's result. The vf115 call (receiver = the object returned by 0x00424330: class unknown,
// slot 115 = +0x1CC; pop 4 from the frame: its only push is 0x2003E8 and the `pop edi ; pop esi ; ret 4` after it balances only with 4 popped)
// goes through a naked thunk that enters it with the original's EAX (= obj) and EDX (= its vtable), because its result reaches EAX (callee-EAX rule).
// The hook is called through a naked thunk with EAX = its own address like the original's `mov eax,[0x6A8C88] ; call eax`; its EAX result is kept.
// With a null hook the original executes INT3 (0x0056E5BD, 0x0056E5D8, 0x0056E60A, 0x0056E625, 0x0056E684, 0x0056E6AC); after a resumed trap EAX = 0
// and the record pointer is 0 (`mov esi,eax` at 0x0056E5BE / 0x0056E60B / 0x0056E685): written as __debugbreak() and a null record (not driven).
// Verified in the function lab (tests/lab/FUN_0056e590.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// the null-handler hook, entered like the original (EAX = the hook's address, no argument, plain RET); returns its EAX
__declspec(naked) uint32_t __fastcall FUN_0056e590_CallHook(uint32_t /*hook*/) {
    __asm {
        mov  eax, ecx
        call eax
        ret
    }
}

// slot 115 (+0x1CC) of obj with one argument, entered like the original: ECX = EAX = obj, EDX = its vtable
__declspec(naked) uint32_t __fastcall FUN_0056e590_Vf115(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  eax, ecx
        push edx
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 1CCh]
        ret
    }
}

// hook() or INT3 when it is null; returns the EAX the original has afterwards
uint32_t FUN_0056e590_Hook() {
    const uint32_t hook = h2::g<uint32_t>(0x006A8C88);
    if (hook != 0u) return FUN_0056e590_CallHook(hook);
    __debugbreak();
    return 0u;
}

// element 0 of the list at [p+off]; eax = the EAX the original has afterwards
uint8_t* FUN_0056e590_Elem0(void* p, uint32_t off, uint32_t& eax) {
    void* list = h2::rdp(p, off);
    if (h2::rd<uint32_t>(list, 8) != 0u) {
        const uint32_t first = h2::rd<uint32_t>(list, 4);
        const uint32_t base = h2::rd<uint32_t>(h2::rdp(list, 0), 0);
        eax = base;
        return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(base + first * 8u));
    }
    const uint32_t hook = h2::g<uint32_t>(0x006A8C88);
    if (hook != 0u) { eax = FUN_0056e590_CallHook(hook); return static_cast<uint8_t*>(p); }
    __debugbreak();
    eax = 0u;
    return nullptr;
}

// the type check of a scalar parameter (type byte 0 or 1): `mov al,[rec+4]`, hook on a mismatch
void FUN_0056e590_Check(const uint8_t* rec, uint32_t& eax) {
    const uint8_t t = h2::rd<uint8_t>(rec, 4);
    eax = (eax & 0xFFFFFF00u) | t;
    if (t != 0u && t != 1u) eax = FUN_0056e590_Hook();
}
} // namespace

uint32_t __fastcall FUN_0056e590(void* /*ecx*/, void* /*edx*/, void* p) {
    uint32_t eax = 0u;
    uint8_t* out = FUN_0056e590_Elem0(p, 8, eax);
    FUN_0056e590_Check(out, eax);
    h2::wr<uint8_t>(out, 4, 1);
    h2::wr<uint32_t>(out, 0, 0u);
    uint8_t* in = FUN_0056e590_Elem0(p, 4, eax);
    FUN_0056e590_Check(in, eax);
    void* obj = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), h2::rd<uint32_t>(in, 0));
    if (obj == nullptr) return 0u;
    eax = FUN_0056e590_Vf115(obj, 0x002003E8u);
    if ((eax & 0xFFu) == 0u) return eax;
    const uint8_t field = h2::rd<uint8_t>(obj, 0x1162);
    eax = (eax & 0xFFFFFF00u) | field;
    if (field == 0u) return eax;
    out = FUN_0056e590_Elem0(p, 8, eax);
    FUN_0056e590_Check(out, eax);
    h2::wr<uint8_t>(out, 4, 1);
    h2::wr<uint32_t>(out, 0, 1u);
    return eax;
}

} // namespace h2::impl
