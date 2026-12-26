// ZActionArbiter_ActorAlive -- 0x004625C0 -- is this actor object alive? false for null; otherwise it must answer vf115(0x002007D0) with a non-zero AL (a "has/is of kind" query on the
// ZGEOM, slot 115 = +0x1CC) and its vf337 (+0x544, the actor's health/handle getter) must be non-zero. PS2 `ZActionArbiter::ActorAlive(ZGEOM*)` (zactionarbiter.cpp).
//
//   uint32_t __thiscall ZActionArbiter_ActorAlive(void* arbiter /*ECX, never read*/, void* actor);     // RET 4, one stack argument; reimplemented as __fastcall(ecx, entryEax /*edx*/, actor)
//
//   if (!actor) return (entryEax & 0xFFFFFF00);                    // `xor al,al` only: EAX bits 8..31 = the CALLER's EAX -> entryEax
//   r1 = actor.vf115(0x2007D0);                                    // `mov eax,[esi] ; push 0x2007D0 ; mov ecx,esi ; call [eax+0x1CC]` (EAX at the call = the actor's vtable pointer; RET 4)
//   if ((uint8)r1 == 0) return (r1 & 0xFFFFFF00);                  // `test al,al ; jz ; xor al,al`: bits 8..31 are what vf115 left
//   r2 = actor.vf337();                                            // `mov edx,[esi] ; mov ecx,esi ; call [edx+0x544]` (EAX at the call = r1; no argument, plain RET)
//   return (r2 & 0xFFFFFF00) | (r2 != 0);                          // `test eax,eax ; setnz al`: only AL written
//
// EAX AT THE RET (R1 + callee-EAX rule): every return writes only AL, so bits 8..31 come from entryEax or from the callee that was entered last. Both virtual calls go through naked
// preload thunks that enter the callee with the original's EAX (the receiver is a pointer argument, any class). The slot targets read: vf115 = ZGEOM 0x0043E880 (`mov al,..` only, RET 4; the
// same function in all 114 vtables that list slot 115), vf337 = ZActor 0x00465500 / ZPlayer 0x0045B7A0 (`mov eax,[ecx+..] ; ret`, no argument, full EAX).
// Convention from the asm (ECX never read, one stack argument, RET 4) and the callers 0x00461621 / 0x00461B85 (`push actor ; mov ecx,this ; call ; test al,al`).
// Verified in the function lab (tests/lab/ZActionArbiter_ActorAlive.cpp; EaxThunk), full EAX compared. Not hooked into the game.
#include <cstdint>

namespace h2::impl {

namespace {
// mov ecx,[esp+4](actor) ; mov eax,[ecx] ; push 0x002007D0 ; call [eax+0x1CC]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZActionArbiter_ActorAlive_Call115(void* /*actor*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 0x002007D0
        call dword ptr [eax + 0x1CC]
        ret  4
    }
}
// mov ecx,[esp+4](actor) ; mov eax,[esp+8](eaxIn) ; mov edx,[ecx] ; call [edx+0x544]    (EAX = the vf115 result at the call; no stack argument)
__declspec(naked) uint32_t __stdcall ZActionArbiter_ActorAlive_Call337(void* /*actor*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x544]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZActionArbiter_ActorAlive(void* /*self*/, uint32_t entryEax, void* actor) {
    if (!actor) return entryEax & 0xFFFFFF00u;
    const uint32_t r1 = ZActionArbiter_ActorAlive_Call115(actor);
    if ((r1 & 0xFFu) == 0u) return r1 & 0xFFFFFF00u;
    const uint32_t r2 = ZActionArbiter_ActorAlive_Call337(actor, r1);
    return (r2 & 0xFFFFFF00u) | (r2 != 0u ? 1u : 0u);
}

} // namespace h2::impl
