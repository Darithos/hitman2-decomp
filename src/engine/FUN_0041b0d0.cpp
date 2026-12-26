// FUN_0041b0d0 -- 0x0041B0D0 -- sysmemps2new.cpp: find the node of an iterated container whose key matches, subtract a byte range from its size, and adjust a per-block counter array.
//
//   uint32_t __thiscall FUN_0041b0d0(void* this, uint32_t key, uint32_t pos, uint32_t len);   // RET 12; EAX paths below (entryEax: the early exit never writes EAX)
//
//   it = [this+0x20] (the container, loaded pointer: any class); if it == 0: return entryEax (no write to EAX on that path).
//   it->vt[0x48/4 = 18](iter);  node = it->vt[0x54/4 = 21](iter) (the iterator step: a 12-byte local `iter`, the original's `sub esp,0xc` frame, the same address for both calls);
//   while (node) { if (0x00619070(node[0], key) == 0) break;  node = [this+0x20]->vt[21](iter); }      // 0x00619070: __cdecl, 2 arguments (add esp,8), result tested only
//   if (!node) return node (= 0; the EAX of the failed step is 0).
//   found: node[2] -= len;  S = node[4];  q1 = pos / S;  q2 = (pos + len) / S;      (unsigned `div`; S == 0 faults in the original too: the test never uses it)
//      array = node[3];  if (q1 == q2) { array[q1] -= len; return &array[q1]; }
//      array[q1] += pos - (q1 + 1) * S;  r = pos - node[4] * q2 + len;  (node[4] re-read from memory)  if (r != 0) array[q2] -= r;  (array re-read)
//      for (k = q1 + 1; k < q2; ++k) array[k] -= node[4];   (array and node[4] re-read each pass)   return q2.
//
// EAX at every `ret` (all spelled out above): entryEax / 0 / &array[q1] / q2.
// Callee-EAX (rule callee-EAX): the step calls go through a naked preload thunk that enters the callee with the original's EAX (the vtable pointer at the first call, &iter at the loop's calls); the result of the step
// (esi = EAX after the call) is dereferenced, so a slot that did not write EAX would hand that entry value on. The test's slot-21 mock logs which entry EAX it got and sometimes returns it (vtable case).
// Convention from the asm only (ECX read as `this` first; RET 12); the function is reached through a vtable (no direct caller checked).
// pad 0041B109(7 bytes, skipped: `lea esp,[esp]` + nops before the loop head). Writes its own arg slot 1 (`mov [esp+0x20],edx`): callee-pop, harmless.
// Verified in the function lab (tests/lab/FUN_0041b0d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t Ld(uint32_t addr) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(addr)), 0); }
inline void St(uint32_t addr, uint32_t v) { h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(addr)), 0, v); }

// mov ecx, obj ; mov eax, eaxIn ; call [[ecx] + byteOff] with one stack argument (callee RET 4): enters the callee with the EAX the original had: at the FIRST step call (0x0041B0EB..0x0041B0F8
// `mov eax,[ecx]` ... `call [eax+0x54]`) EAX = the vtable pointer, at the step calls inside the loop (`mov edx,[ecx]` ... `lea eax,[esp+0x10]` ... `call [edx+0x54]`) EAX = the address of the frame.
__declspec(naked) uint32_t __stdcall FUN_0041b0d0_StepEax(void* /*obj*/, uint32_t /*byteOff*/, void* /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 16]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  edx, [edx]
        push dword ptr [esp + 12]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_0041b0d0(void* self, uint32_t entryEax, uint32_t key, uint32_t pos, uint32_t len) {
    void* it = h2::rdp(self, 0x20);
    if (it == nullptr) return entryEax;
    uint32_t iter[3];                                                         // the original's 12-byte frame area passed to both slots
    h2::vcall<uint32_t>(it, 18, static_cast<void*>(iter));                    // result ignored
    it = h2::rdp(self, 0x20);
    uint32_t node = FUN_0041b0d0_StepEax(it, 0x54, iter, h2::rd<uint32_t>(it, 0));   // vtable 21 (call [eax+0x54]), EAX = the vtable pointer
    if (node == 0) return 0u;
    for (;;) {
        if (h2::callCdecl<uint32_t>(0x00619070, Ld(node), key) == 0) break;
        it = h2::rdp(self, 0x20);
        node = FUN_0041b0d0_StepEax(it, 0x54, iter, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(iter)));   // EAX = &iter (`lea eax,[esp+0x10]`)
        if (node == 0) return 0u;
    }
    St(node + 8, Ld(node + 8) - len);
    const uint32_t S = Ld(node + 0x10);
    const uint32_t q1 = pos / S;
    const uint32_t q2 = (pos + len) / S;
    uint32_t arr = Ld(node + 0xC);
    if (q1 == q2) {
        St(arr + q1 * 4, Ld(arr + q1 * 4) - len);
        return arr + q1 * 4;
    }
    arr = Ld(node + 0xC);
    St(arr + q1 * 4, Ld(arr + q1 * 4) + (pos - (q1 + 1) * S));
    const uint32_t r = pos - Ld(node + 0x10) * q2 + len;
    if (r != 0) {
        arr = Ld(node + 0xC);
        St(arr + q2 * 4, Ld(arr + q2 * 4) - r);
    }
    for (uint32_t k = q1 + 1; k < q2; ++k) {
        arr = Ld(node + 0xC);
        const uint32_t s = Ld(node + 0x10);
        St(arr + k * 4, Ld(arr + k * 4) - s);
    }
    return q2;
}

} // namespace h2::impl
