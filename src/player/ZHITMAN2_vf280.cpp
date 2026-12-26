// ZHITMAN2 vtable slot 280 -- 0x00517FF0 -- "set the current object": clears this+0x11B3 and, depending on the class name of the object passed in (vf177 -> name at +4,
// default "" at 0x00684A94), runs the select / deselect helpers.
//
//   uint32_t __thiscall ZHITMAN2_vf280(ZHITMAN2* this, ZGEOM* obj);   // RET 4; obj may be null. EAX: see below (partly the caller's EAX!)
//
// if (this->byte1143 != 0) return;                                   // EAX = (caller's EAX & 0xFFFFFF00) | byte1143  (the original only writes AL) -> second parameter `entryEax`
// this->dword11B3 = 0;
// if (obj) {
//     ci = obj.vf177();  name = ci->+4 ? ci->+4 : "";                // 0x684A94 is the empty string
//     r = callThis(0x00518130, this, name);                          // __thiscall, RET 4; only AL is tested
//     if ((uint8_t)r == 0) return r;                                 // EAX = the full 0x00518130 result (upper bits as the callee leaves them)
//     name = ci->+4 ? ci->+4 : "";                                   // re-read after the call
//     c = callCdecl(0x00619070, name, 0x0068F5BC);                   // string compare, __cdecl, 2 stack dwords (the caller pops them)
//     if (c == 0) {
//         callThis(0x005177D0, this, 0);                             // __thiscall, RET 4, result discarded
//         this.vf271(0xB, 0);  this.vf271(0xA, 0);                   // slot 271 (disp 0x43C), results discarded; then continue at L8b below
//         goto L8b;
//     }
// }
// r482 = callThis(0x00482EE0, this, obj);                            // __thiscall, RET 4; ENTERED WITH EAX = (obj ? c : entryEax & 0xFFFFFF00), see below
// if (!obj) return r482;                                             // EAX = the 0x00482EE0 result (nothing writes EAX between the call and the RET)
// L8b:
// r = obj.vf115(0x001007D1);                                         // slot 115 (disp 0x1CC); only AL is tested
// if ((uint8_t)r == 0) return r;                                     // EAX = the full vf115 result
// ci = obj.vf177();  name = ci->+4 ? ci->+4 : "";
// if (fastcall5B2020(name, 0x0068F640) == 0)                         // 0x005B2020: __fastcall (ECX = string, EDX = pattern), plain RET, result in EAX (full dword tested)
//     return callThis(0x0051C190, this, obj);                        // __thiscall, RET 4: EAX = its result
// name = ci->+4 ? ci->+4 : "";                                       // re-read of the SAME class-info pointer (not a new vf177 call)
// r = callCdecl(0x00619070, name, 0x0068F5BC);
// if (r == 0) this->byte1154 = 0;                                    // `mov [ebp+0x1154],al` with al == 0
// return r;                                                          // 0 or the non-zero compare result
//
// EAX AT CALL SITES THAT MATTER (callees that can return without writing EAX hand the CALLER's EAX back; checked in the exe):
//  * 0x00482EE0 with a null argument runs `call [this+0x3BC]` (ZHITMAN2 slot 239 = 0x004709E0, which can return with only `xor al,al`) before writing EAX, so its result carries the
//    EAX it was ENTERED with. The original enters with the value of the instruction stream: obj == null -> EAX = (entryEax & 0xFFFFFF00) (AL = byte1143 = 0 at that point, nothing
//    else wrote EAX); obj != null (the compare result was non-zero) -> EAX = that compare result. Called through the naked thunk CallThisEax1 with that EAX.
//  * vf177: some implementations are a bare `ret` (0x00404C80, 0x00403FE0), which returns the EAX it was entered with, and the original enters with EAX = the vtable pointer
//    (`mov eax,[esi]; mov ecx,esi; call [eax+0x2C4]`). Called through the naked thunk VcallVtEax0 which sets up exactly that register state.
//  * 0x00518130, 0x00619070, 0x005B2020, 0x0051C190, vf115 (0x0043E880 in every vtable) and ZHITMAN2 vf271 (0x00516F30) all write EAX before any other use, so their results
//    do not depend on the EAX at the call.
// Verified in the function lab (tests/lab/ZHITMAN2_vf280.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
const uint32_t kEmptyName = 0x00684A94u;
inline uint32_t NameOf(const void* ci) {                      // `mov eax,[edi+4]; test eax,eax; jnz ..; mov eax,0x684a94`
    const uint32_t n = rd<uint32_t>(ci, 4);
    return n ? n : kEmptyName;
}
typedef uint32_t(__fastcall* Fn5B2020)(uint32_t ecx, uint32_t edx);

// __thiscall original with ONE stack argument and EAX preloaded:   push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   (the callee pops the argument)
__declspec(naked) uint32_t __stdcall CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call dword ptr [esp + 8]
        ret  16
    }
}
// Virtual call without stack arguments with the register state of `mov eax,[esi] ; mov ecx,esi ; call [eax+disp]`: ECX = obj, EAX = the vtable pointer.
__declspec(naked) uint32_t __stdcall VcallVtEax0(const void* obj, uint32_t disp) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        call dword ptr [eax + edx]
        ret  8
    }
}
inline const void* ClassInfoOf(const void* obj) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(VcallVtEax0(obj, 177u * 4u))); }
} // namespace

uint32_t __fastcall ZHITMAN2_vf280(void* self, uint32_t entryEax, void* obj) {
    const uint8_t b1143 = rd<uint8_t>(self, 0x1143);
    if (b1143 != 0) return (entryEax & 0xFFFFFF00u) | b1143;
    wr<uint32_t>(self, 0x11B3, 0u);
    uint32_t eaxAt482EE0 = entryEax & 0xFFFFFF00u;           // obj == null: AL = byte1143 = 0, upper bits are the caller's
    bool selected = false;                                   // true: reached L8b through the 0x005177D0 / vf271 sequence (skips 0x00482EE0)
    if (obj != nullptr) {
        const void* ci = ClassInfoOf(obj);
        const uint32_t r = h2::callThis<uint32_t>(0x00518130, self, NameOf(ci));
        if (static_cast<uint8_t>(r) == 0) return r;
        const uint32_t cmp = h2::callCdecl<uint32_t>(0x00619070, NameOf(ci), 0x0068F5BCu);
        if (cmp == 0) {
            h2::callThis<uint32_t>(0x005177D0, self, 0u);
            h2::vcall<uint32_t>(self, 271, 0xBu, 0u);
            h2::vcall<uint32_t>(self, 271, 0xAu, 0u);
            selected = true;
        }
        eaxAt482EE0 = cmp;
    }
    if (!selected) {
        const uint32_t r482 = CallThisEax1(h2::resolveCall(0x00482EE0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), eaxAt482EE0,
                                           static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)));
        if (obj == nullptr) return r482;
    }
    const uint32_t r115 = h2::vcall<uint32_t>(obj, 115, 0x001007D1u);
    if (static_cast<uint8_t>(r115) == 0) return r115;
    const void* ci = ClassInfoOf(obj);
    const uint32_t m = reinterpret_cast<Fn5B2020>(h2::resolveCall(0x005B2020))(NameOf(ci), 0x0068F640u);
    if (m == 0) return h2::callThis<uint32_t>(0x0051C190, self, obj);
    const uint32_t r = h2::callCdecl<uint32_t>(0x00619070, NameOf(ci), 0x0068F5BCu);
    if (r == 0) wr<uint8_t>(self, 0x1154, 0);
    return r;
}

} // namespace h2::impl
