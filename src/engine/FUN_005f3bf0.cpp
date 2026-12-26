// FUN_005f3bf0 -- 0x005F3BF0 -- sound.cpp: create the DirectSound device of a sound engine (EAX.DLL variant): enumerate the devices (0x006194D0, a `jmp [0x0063B01C]` import thunk: stdcall (callback
// 0x005F34B0, context 0), RET 8), create the device into this+0xA274 through the import EAX.DLL ordinal 6 ([0x0063B024]: stdcall (guid 0, &device, outer 0), RET 12, an HRESULT), set the cooperative
// level (IDirectSound vtable +0x18: this, hwnd = this.vf36(), level 2; stdcall RET 12) and read the device caps (+0x10: this, &caps with caps.dwSize = 0x60; RET 8); every failing HRESULT is reported
// through 0x005FC2E0 (register convention ECX = hr, EDX = text) and the function returns 0 in AL; on success it returns whether this.vf43() is non-zero.
//
//   uint32_t __thiscall FUN_005f3bf0(void* this);            // plain RET, no stack argument (ECX = this is read first: `mov edi,ecx`)
//
//   r = 0x006194D0(0x005F34B0, 0);   if (r) return r & 0xFFFFFF00;                                                       // `xor al,al`: the import's result with AL cleared
//   r = [0x0063B024](0, this+0xA274, 0);   if (r) return 0x005FC2E0(r /*ECX*/, 0x0069D850 /*EDX*/) & 0xFFFFFF00;      // EAX = the reporter's result (entered with EAX = hr = ECX) with AL cleared
//   hwnd = this.vf36();                                      // `call [vt+0x90]`, no argument; entered with EAX = the vtable pointer
//   r = ds.SetCooperativeLevel(hwnd, 2);  if (r) return 0x005FC2E0(r, 0x0069D838) & 0xFFFFFF00;                          // ds = [this+0xA274]; COM vtable +0x18
//   caps.dwSize = 0x60;  r = ds.GetCaps(&caps);  if (r) return 0x005FC2E0(r, 0x0069D828) & 0xFFFFFF00;                  // COM vtable +0x10; caps is a 0x60-byte frame buffer
//   a = this.vf43();                                         // `call [vt+0xAC]`, no argument, entered with EAX = 0 (the HRESULT just tested); `test al,al ; setnz al`
//   return (a & 0xFFFFFF00) | ((a & 0xFF) != 0);
//
// EAX: callee-EAX rule applied: the three 0x005FC2E0 calls go through a naked preload thunk (EAX = ECX = hr at the call), vf36 and vf43 through naked thunks with the original's entry EAX
// (vtable pointer / 0). The two imports are stdcall with the pop counts of their Win32 / EAX.DLL prototypes (DirectSoundEnumerate 2 args, DirectSoundCreate 3 args: an EAX.DLL ordinal; the lab
// mocks pop 8 / 12; not confirmable from a caller, see the limits), the IAT dword is read through h2::g (an .rdata constant). R2: the caps frame buffer has the original's 0x60 bytes. Slots 36 / 43 of
// this (receiver unknown, not in data/vtables_raw.json). Verified in the function lab (tests/lab/FUN_005f3bf0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uintptr_t F3BF0_target = 0;
uintptr_t __cdecl F3BF0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): F3BF0_target = the (lab-resolvable) address; EAX, ECX and EDX are preserved.
__declspec(naked) void __stdcall F3BF0_Prep(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push edx
        push dword ptr [esp + 16]
        call F3BF0_Resolve
        add  esp, 4
        mov  dword ptr [F3BF0_target], eax
        pop  edx
        pop  ecx
        pop  eax
        ret  4
    }
}
// ecx = hr ; edx = text ; eax = hr (the original's `mov ecx,eax` leaves EAX = hr) ; call 0x005FC2E0 (register convention, plain RET)
__declspec(naked) uint32_t __stdcall F3BF0_Report(uint32_t /*hr*/, uint32_t /*text*/) {
    __asm {
        push 0x005FC2E0
        call F3BF0_Prep
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [esp + 8]
        mov  eax, ecx
        call dword ptr [F3BF0_target]
        ret  8
    }
}
// mov eax,[ecx] (the vtable pointer, EAX at the call) ; call [eax+0x90]
__declspec(naked) uint32_t __stdcall F3BF0_Call36(void* /*self*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 90h]
        ret  4
    }
}
// xor eax,eax (the tested HRESULT) ; mov edx,[ecx] ; call [edx+0xAC]
__declspec(naked) uint32_t __stdcall F3BF0_Call43(void* /*self*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        xor  eax, eax
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0ACh]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005f3bf0(void* self, void* /*edx*/) {
    uint32_t caps[24];                                           // 0x60 bytes: the callee may write all of it (R2)
    const uint32_t r1 = h2::callStd<uint32_t>(0x006194D0, 0x005F34B0u, 0u);
    if (r1 != 0u) return r1 & 0xFFFFFF00u;
    void* const slot = reinterpret_cast<uint8_t*>(self) + 0xA274;
    typedef uint32_t(__stdcall * CreateFn)(uint32_t, void*, uint32_t);
    const uint32_t r2 = reinterpret_cast<CreateFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B024)))(0u, slot, 0u);
    if (r2 != 0u) return F3BF0_Report(r2, 0x0069D850u) & 0xFFFFFF00u;
    const uint32_t hwnd = F3BF0_Call36(self);
    void* const ds = h2::rdp(slot, 0);
    typedef uint32_t(__stdcall * Coop)(void*, uint32_t, uint32_t);
    const uint32_t r3 = reinterpret_cast<Coop>(static_cast<uintptr_t>(h2::rd<uint32_t>(h2::rdp(ds, 0), 0x18)))(ds, hwnd, 2u);
    if (r3 != 0u) return F3BF0_Report(r3, 0x0069D838u) & 0xFFFFFF00u;
    void* const ds2 = h2::rdp(slot, 0);
    caps[0] = 0x60u;
    typedef uint32_t(__stdcall * Caps)(void*, void*);
    const uint32_t r4 = reinterpret_cast<Caps>(static_cast<uintptr_t>(h2::rd<uint32_t>(h2::rdp(ds2, 0), 0x10)))(ds2, caps);
    if (r4 != 0u) return F3BF0_Report(r4, 0x0069D828u) & 0xFFFFFF00u;
    const uint32_t a = F3BF0_Call43(self);
    return (a & 0xFFFFFF00u) | ((a & 0xFFu) != 0u ? 1u : 0u);
}

} // namespace h2::impl
