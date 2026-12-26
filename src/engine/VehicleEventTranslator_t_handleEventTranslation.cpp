// VehicleEventTranslator_t_handleEventTranslation -- 0x00568190 -- hm2_event_translators.cpp: VehicleEventTranslator_t::handleEventTranslation(src, name, args) (Ghidra name),
// reached only through the .rdata slot 0x0065D71C (no direct caller). Asks src for the event object of `name`, takes its argument vector and fills it from the dword array
// `args`, in one of three layouts chosen by a case-insensitive compare of `name` (__strcmpi 0x00619070, __cdecl):
//
//   uint32_t __stdcall handleEventTranslation(void* src, const char* name, uint32_t* args);   // RET 12; ECX is not read (overwritten first); EAX = r below (0 when r == 0)
//
//   r = src->vf6(name);                         // [vt+0x18], one pop; EAX = r (callee-EAX rule: preloaded with src's vtable pointer, as in the original)
//   if (!r) return 0;
//   vec = r->vf19();                            // [vt+0x4C], no pop; vec = {T** data; uint32_t start; uint32_t count}, element k = *vec->data + (start + k) * 8 (8-byte variant)
//   if (__strcmpi(name, 0x00693A60) == 0) {     // 7 elements: e(k)->0x00567360(2) (set type), e->type = 2, e->value = args[k] for k = 0..5; the last with type 1 and args[6]
//   } else if (__strcmpi(name, 0x00693A50) == 0) {   // 3 elements: 0x005690D0(e(0), args[0]); 0x00569090(0x00569110(vec, 1), args[1]); 0x00569090(0x00569110(vec, 2), args[2])
//   } else {                                    // 8 elements: 0x005690D0(0x00569110(vec, k), args[k]) for k = 0..6, then 0x00569090(0x00569110(vec, 7), args[7])
//   }
//   return r;
//
// Element addressing is inlined for the 7- and 3-element layouts with the script engine's null-handler check: when count <= k the handler [0x006A8C88] is called (`call eax`,
// no argument) and the element pointer becomes the dword in the original's `args` ARGUMENT SLOT ([esp+0x18] / [esp+0x1C]), which the 7-element layout also uses as its temporary
// for the previous args[k-1] (writes own arg slot; the src slot gets r as well; RET 12 = callee-pop, the caller never reads them): modelled here by the local `slot`. With a
// null handler the original executes an INT3 and goes on with the element pointer = EAX = the null handler = 0 (`int3 ; mov edi,eax` / `mov esi,eax` in the 7-element layout:
// Ghidra's listing drops these 2-byte moves after each INT3, the exe bytes have them; the 3-element layout's INT3 is followed by its shared code with EAX = 0): modelled as
// `__debugbreak()` + a null element. In the 7-element layout the original then stores through that null pointer (its own page-0 fault).
// Each args[k] is read BEFORE the element's setter call (the original pushes it, or keeps it, before the nested call), as here.
// Callees: 0x00567360 / 0x005690D0 / 0x00569090 / 0x00569110: __thiscall RET 4 (ECX = element / vector), no EDX input; __strcmpi: __cdecl (add esp,8 after both calls).
// Global: 0x006A8C88 (the null handler pointer), read before each check (one read per check, as in the original).
// Verified in the function lab (tests/lab/VehicleEventTranslator_t_handleEventTranslation.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// src->vf6(name) entered with EAX = src's vtable pointer, as in the original (`mov eax,[ecx] ; push edi ; call [eax+0x18]`): its result is returned by the function.
__declspec(naked) uint32_t __fastcall VehicleEventTranslator_t_handleEventTranslation_vf6(void* /*src*/, uint32_t /*name*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        push edx
        call dword ptr [eax + 0x18]
        ret
    }
}
// r->vf19() entered with EAX = r, as in the original (`mov ebx,eax ; mov edx,[ebx] ; mov ecx,ebx ; call [edx+0x4c]`).
__declspec(naked) void* __fastcall VehicleEventTranslator_t_handleEventTranslation_vf19(void* /*r*/) {
    __asm {
        mov  edx, dword ptr [ecx]
        mov  eax, ecx
        call dword ptr [edx + 0x4c]
        ret
    }
}
// element k of vec as the inline code computes it: *vec->data + start * 8 + k * 8 (32-bit wrap)
uint8_t* VehicleEventTranslator_t_handleEventTranslation_elem(const void* vec, uint32_t k) {
    const uint32_t base = h2::rd<uint32_t>(h2::rdp(vec, 0), 0);
    return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(base + h2::rd<uint32_t>(vec, 4) * 8u + k * 8u));
}
} // namespace

uint32_t __fastcall VehicleEventTranslator_t_handleEventTranslation(void* /*ecx*/, void* /*edx*/, void* src, const char* name, uint32_t* args) {
    const uint32_t r = VehicleEventTranslator_t_handleEventTranslation_vf6(src, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(name)));
    if (r == 0) return 0;
    void* const rp = reinterpret_cast<void*>(static_cast<uintptr_t>(r));
    void* const vec = VehicleEventTranslator_t_handleEventTranslation_vf19(rp);
    if (h2::callCdecl<int>(0x00619070, name, 0x00693A60u) == 0) {
        uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(args));   // the original's args argument slot
        uint8_t* e = nullptr;
        for (uint32_t k = 0; k < 6; ++k) {
            if (h2::rd<uint32_t>(vec, 8) > k) {
                e = VehicleEventTranslator_t_handleEventTranslation_elem(vec, k);
            } else {
                const uint32_t h = h2::g<uint32_t>(0x006A8C88);
                if (h != 0) {
                    reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(h))();
                    e = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(slot));
                } else {
                    __debugbreak();   // the original's INT3, then `mov edi,eax` (EAX = the null handler = 0)
                    e = nullptr;
                }
            }
            const uint32_t v = h2::rd<uint32_t>(args, 4 * k);
            slot = v;
            h2::callThis<uint32_t>(0x00567360, e, 2u);
            h2::wr<uint8_t>(e, 4, 2);
            h2::wr<uint32_t>(e, 0, v);
        }
        uint8_t* e6 = nullptr;
        if (h2::rd<uint32_t>(vec, 8) > 6) {
            e6 = VehicleEventTranslator_t_handleEventTranslation_elem(vec, 6);
        } else {
            const uint32_t h = h2::g<uint32_t>(0x006A8C88);
            if (h != 0) {
                reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(h))();
                e6 = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(slot));
            } else {
                __debugbreak();   // INT3, then `mov esi,eax` (0)
                e6 = nullptr;
            }
        }
        const uint32_t v6 = h2::rd<uint32_t>(args, 0x18);
        h2::callThis<uint32_t>(0x00567360, e6, 1u);
        h2::wr<uint32_t>(e6, 0, v6);
        h2::wr<uint8_t>(e6, 4, 1);
        return r;
    }
    if (h2::callCdecl<int>(0x00619070, name, 0x00693A50u) == 0) {
        uint8_t* e0;
        if (h2::rd<uint32_t>(vec, 8) > 0) {
            e0 = VehicleEventTranslator_t_handleEventTranslation_elem(vec, 0);
        } else {
            const uint32_t h = h2::g<uint32_t>(0x006A8C88);
            if (h != 0) {
                reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(h))();
                e0 = reinterpret_cast<uint8_t*>(args);
            } else {
                __debugbreak();
                e0 = nullptr;   // EAX = the null handler value
            }
        }
        h2::callThis<uint32_t>(0x005690D0, e0, h2::rd<uint32_t>(args, 0));
        for (uint32_t k = 1; k < 3; ++k) {
            const uint32_t v = h2::rd<uint32_t>(args, 4 * k);
            void* const p = h2::callThis<void*>(0x00569110, vec, k);
            h2::callThis<uint32_t>(0x00569090, p, v);
        }
        return r;
    }
    for (uint32_t k = 0; k < 8; ++k) {
        const uint32_t v = h2::rd<uint32_t>(args, 4 * k);
        void* const p = h2::callThis<void*>(0x00569110, vec, k);
        h2::callThis<uint32_t>(k == 7 ? 0x00569090 : 0x005690D0, p, v);
    }
    return r;
}

} // namespace h2::impl
