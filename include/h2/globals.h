// Access to the game's GLOBAL variables (the exe's .data / .bss: `mov eax,[0x006A8C64]`) from a reimplementation.
//
// The accessors are plain absolute-address accesses: in the hook DLL (injected into hitman2.exe) and in the function lab (where the pristine exe's image is mapped at the
// SAME addresses) the address is the same, so there is nothing to translate. Why they exist anyway:
//   * one grep-able spelling for "this function touches global 0x006A8C64";
//   * every access is a real memory access in source order (like the original's loads/stores): a compiler barrier (_ReadWriteBarrier) sits on both sides, so the optimiser
//     neither merges two reads, nor moves object memory accesses across it (matters when an object aliases a global);
//   * in the lab (H2_LAB) every access is reported to a hook, so the test fails when the reimplementation touches a global the test did not declare
//     (tests/lab/lab.h Scene::global; the original's globals are checked statically by tools/globals_scan.py).
// In the hook DLL `globalTouch` is empty and the barrier is a compile-time construct only: each accessor compiles to ONE `mov` with an absolute address operand
// (`mov eax,dword ptr ds:[0x006A8C84]`; verified in the DLL, see docs/FNLAB.md "Global fixtures"). A volatile pointer would cost an extra `mov reg,imm32` in MSVC for loads.
//
//   h2::g<uint32_t>(0x006A8C64)            read a global (any scalar: uint8_t/uint16_t/uint32_t/int/float/double)
//   h2::gset<uint8_t>(0x006ADC93, v)       write a global
//   h2::gp(0x006A8C64)                     the 32-bit pointer STORED in a global (g_pSysInterface), as void*: use with rd/wr/vcall
//   h2::gaddr(0x0068E380)                  the ADDRESS of a global (what `mov eax,0x6AB7F8` / `push 0x6A8350` yields); not an access
// A global that is an array / table: h2::g<uint32_t>(0x006A0000 + 4 * i). Only .data/.bss addresses; constants in .rdata are read with g<> too (they are real in the lab).
#pragma once
#include <intrin.h>
#include <cstdint>
#include <type_traits>

namespace h2 {

#ifdef H2_LAB
inline void (*g_labGlobalHook)(uintptr_t addr, unsigned size, bool write) = nullptr;
inline void globalTouch(uintptr_t a, unsigned n, bool w) { if (g_labGlobalHook) g_labGlobalHook(a, n, w); }
#else
inline void globalTouch(uintptr_t, unsigned, bool) {}
#endif

template <class T> __forceinline T g(uintptr_t addr) {
    static_assert(std::is_arithmetic_v<T>, "h2::g<T>: scalar globals only (use gaddr + rd/wr for structures)");
    globalTouch(addr, sizeof(T), false);
    _ReadWriteBarrier();
    const T v = *reinterpret_cast<const T*>(addr);
    _ReadWriteBarrier();
    return v;
}

template <class T> __forceinline void gset(uintptr_t addr, T v) {
    static_assert(std::is_arithmetic_v<T>, "h2::gset<T>: scalar globals only (use gaddr + rd/wr for structures)");
    globalTouch(addr, sizeof(T), true);
    _ReadWriteBarrier();
    *reinterpret_cast<T*>(addr) = v;
    _ReadWriteBarrier();
}

__forceinline void* gp(uintptr_t addr) { return reinterpret_cast<void*>(static_cast<uintptr_t>(g<uint32_t>(addr))); }

__forceinline void* gaddr(uintptr_t addr) { return reinterpret_cast<void*>(addr); }

} // namespace h2
