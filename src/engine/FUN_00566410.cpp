// FUN_00566410 -- 0x00566410 -- guardarbiter_if.cpp (module guess from the tracked row before it): a script-interface call method of the
// OpaqueCallParameters_t& kind (the class registers such methods with CGuardArbiter_if::registerCallMethod 0x005661D0). It reads three call
// parameters P = params->list ([params+4]: { holder** at +0, first index at +4, count at +8 }, 8-byte records { dword value, type byte at +4 } at
// [[holder]] + (first + i) * 8), checked like an operator[] with an assert:
//   for i = 0, 1, 2:  rec = (i < count) ? &records[first + i] : (hook(), (record*)params)      hook = [0x006A8C88] (null-handler hook; INT3 when null)
//   for i = 0, 1:     if (rec->type != 0 && rec->type != 1) hook();    v[i] = rec->value
//   v[2] = rec2->value->vf13()        (virtual slot 13, `call [edx+0x34]`, no stack argument; receiver class unknown)
//   return 0x00461910(ECX = [this+0x14], &v)       (thiscall, RET 4; v = the 12-byte frame block at [esp+0xC])
//
//   uint32_t __thiscall FUN_00566410(void* this, OpaqueCallParameters_t& params);   // RET 4 (thiscall: ECX is read into EBX before it is written)
//   EAX AT THE RET = the result of 0x00461910 (it writes EAX on every path: [edi+4] or the 0x00619070 result, read from its bytes).
//
// The vf13 result goes into v[2] (memory the callee reads), so the vf13 call is made through a naked preload thunk that enters the slot with the
// original's EAX (the record pointer rec2) and EDX (the vtable): a slot that leaves EAX untouched stores rec2 like the original.
// With a null hook the original executes INT3 (0x00566443 / 0x0056645E / 0x0056648C / 0x005664A7 / 0x005664D5); after a resumed trap the record
// pointer is EAX = 0 (`mov esi,eax` at 0x00566444 / 0x0056648D, EAX at 0x005664D6): written as __debugbreak() and a null record.
// Verified in the function lab (tests/lab/FUN_00566410.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// vf13 of the record's object, entered like the original: ECX = object, EDX = its vtable, EAX = the record pointer
__declspec(naked) uint32_t __fastcall FUN_00566410_Vf13(void* /*obj*/, uint32_t /*rec*/) {
    __asm {
        mov  eax, edx
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 34h]
        ret
    }
}

// the null-handler hook [0x006A8C88]: called when set, INT3 when null
inline bool FUN_00566410_Hook() {
    const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
    if (handler != 0u) { reinterpret_cast<void(__cdecl*)()>(handler)(); return true; }
    __debugbreak();
    return false;
}

// parameter i: its record, or the params object itself after the hook (null after a resumed INT3)
inline uint8_t* FUN_00566410_Param(void* params, uint32_t i) {
    void* list = h2::rdp(params, 4);
    if (h2::rd<uint32_t>(list, 8) > i) {
        const uint32_t first = h2::rd<uint32_t>(list, 4);
        const uint32_t base = h2::rd<uint32_t>(h2::rdp(list, 0), 0);
        return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(base + first * 8u + i * 8u));
    }
    return FUN_00566410_Hook() ? static_cast<uint8_t*>(params) : nullptr;
}

// the type check of a scalar parameter (type byte 0 or 1)
inline void FUN_00566410_Check(const uint8_t* rec) {
    const uint8_t t = h2::rd<uint8_t>(rec, 4);
    if (t != 0u && t != 1u) FUN_00566410_Hook();
}
} // namespace

uint32_t __fastcall FUN_00566410(void* self, void* /*edx*/, void* params) {
    uint32_t v[3];
    uint8_t* rec = FUN_00566410_Param(params, 0);
    FUN_00566410_Check(rec);
    v[0] = h2::rd<uint32_t>(rec, 0);
    rec = FUN_00566410_Param(params, 1);
    FUN_00566410_Check(rec);
    v[1] = h2::rd<uint32_t>(rec, 0);
    rec = FUN_00566410_Param(params, 2);
    v[2] = FUN_00566410_Vf13(h2::rdp(rec, 0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec)));
    return h2::callThis<uint32_t>(0x00461910, h2::rdp(self, 0x14), v);
}

} // namespace h2::impl
