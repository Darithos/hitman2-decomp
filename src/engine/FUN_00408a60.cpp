// FUN_00408a60 -- 0x00408A60 -- actions.cpp (called from Update at 0x00408DEF): when the system interface has the flag byte [+0x61] set and the controller object
// (global 0x006A8C68) reports ready (vf13), take its current state record (vf12) and pack it into the 49-byte slot [this+0x1324] of the record buffer that 0x00409150 finds for
// the name block 0x00681E68: three bytes, nine floats converted with _ftol (low byte kept), then 37 more bytes picked from the record.
//
//   uint32_t __thiscall FUN_00408a60(void* this);   // plain RET, no stack arguments; ECX = this (read first: `mov edi,ecx`)
//
//   sys = [0x006A8C64];  if (!byte[sys+0x61]) return sys;                                // EAX = the pointer just loaded
//   r = [0x006A8C68]->vf13();  if (!(uint8_t)r) return r;                                // +0x34, no argument: EAX = its result (entered with EAX = sys: callee-EAX preload)
//   buf = *(uint8_t**)0x00409150(0x00681E68);                                            // __stdcall(name), RET 4; reads no ECX; never null in the original's use
//   rec = [0x006A8C68]->vf12();  if (!rec) return 0;                                     // +0x30, no argument (the global re-read)
//   o = [this+0x1324] (re-read before EVERY store):  buf[o+0..2] = rec bytes +0/+4/+8;  buf[o+3..0xB] = (uint8_t)_ftol(rec.f(+0xC .. +0x2C));
//   buf[o+0xC..0x30] = rec bytes +0x30/+0x34/+0x38/+0x3C/+0x40/+0x44..+0x48/+0x4E..+0x5A/+0x5F..+0x6C;
//   return ([this+0x1324] & 0xFFFFFF00) | rec[0x6C];                                     // the last `mov eax,[edi+0x1324]` ; `mov al,[esi+0x6C]`
//
// The float conversions keep the original's x87 instructions: the naked helper FUN_00408a60_FtolAt does `fld dword ptr [ecx]` and calls _ftol 0x005A145C (no stack arguments,
// so the extra helper frame changes nothing the callee can see). The vf13 call goes through the naked preload thunk FUN_00408a60_Vf13 (EAX = sys at the call, as in the
// original; its result is returned as is when AL is 0).
// Virtual calls on the object stored in 0x006A8C68: slots 13 (+0x34) and 12 (+0x30), no stack arguments; receiver class unknown (a global object pointer); the original's frame
// shows both pop 0 (nothing is pushed for them and the epilogue `pop edi ; pop esi ; pop ebx ; ret` follows the vf13 test directly).
// Globals: 0x006A8C64 and 0x006A8C68 (pointers, read; 0x006A8C68 twice), the address 0x00681E68 passed. Verified in the function lab (tests/lab/FUN_00408a60.cpp). Not hooked
// into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uint32_t FUN_00408a60_ftol;
uintptr_t __cdecl FUN_00408a60_ResolveFtol() { return h2::resolveCall(0x005A145C); }
// (uint8_t)_ftol(*p): `fld dword ptr [ecx]` + `call _ftol` exactly like the original (the value reaches _ftol in ST0)
__declspec(naked) uint32_t __fastcall FUN_00408a60_FtolAt(const void* /*p*/) {
    __asm {
        push ecx
        call FUN_00408a60_ResolveFtol
        mov  dword ptr [FUN_00408a60_ftol], eax
        pop  ecx
        fld  dword ptr [ecx]
        call dword ptr [FUN_00408a60_ftol]
        ret
    }
}
// obj->vf13() entered with EAX = eaxIn (the original's EAX at the call: the g_pSysInterface value), EDX = the vtable as in the original
__declspec(naked) uint32_t __fastcall FUN_00408a60_Vf13(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  eax, edx
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x34]
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_00408a60(void* self, void* /*edx*/) {
    void* sys = h2::gp(0x006A8C64);
    if (h2::rd<uint8_t>(sys, 0x61) == 0) return (uint32_t)(uintptr_t)sys;
    const uint32_t ready = FUN_00408a60_Vf13(h2::gp(0x006A8C68), (uint32_t)(uintptr_t)sys);
    if ((uint8_t)ready == 0) return ready;
    const void* slot = h2::callStd<void*>(0x00409150, (uint32_t)h2::gaddr(0x00681E68));
    uint8_t* buf = static_cast<uint8_t*>(h2::rdp(slot, 0));
    const uint8_t* rec = static_cast<const uint8_t*>(h2::vcall<void*>(h2::gp(0x006A8C68), 12));
    if (!rec) return 0;
    auto put = [&](uint32_t k, uint8_t v) { buf[h2::rd<uint32_t>(self, 0x1324) + k] = v; };
    put(0, rec[0]);
    put(1, rec[4]);
    put(2, rec[8]);
    for (uint32_t k = 0; k < 9; ++k) {
        const uint8_t v = (uint8_t)FUN_00408a60_FtolAt(rec + 0xC + 4 * k);
        put(3 + k, v);
    }
    static const uint8_t src[37] = {0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x45, 0x46, 0x47, 0x48, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56,
                                    0x57, 0x58, 0x59, 0x5A, 0x5F, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C};
    for (uint32_t k = 0; k < 36; ++k) put(0xC + k, rec[src[k]]);
    const uint32_t o = h2::rd<uint32_t>(self, 0x1324);
    buf[o + 0x30] = rec[0x6C];
    return (o & 0xFFFFFF00u) | rec[0x6C];
}

} // namespace h2::impl
