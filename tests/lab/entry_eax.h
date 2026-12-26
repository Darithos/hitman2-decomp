// Calling an ORIGINAL with a chosen EAX at entry.
//
// Some originals return the CALLER's EAX unchanged on a path where they never write EAX (an early `ret`, or `mov al,x` leaving the upper bytes). The hook
// stub copies the entry EAX into EDX for the reimplementations that declare `uint32_t entryEax` as their second parameter, so they can return it too.
// A C++ call cannot choose EAX, so the lab calls the original through this thunk (`mov eax, K ; jmp original`), sets K per case, and passes the same K as
// `entryEax` to the reimplementation:
//
//     lab::EaxThunk th(0x0043F2F0);
//     typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
//     const Fn original = th.as<Fn>();
//     ... const uint32_t k = c.rng.u32();  th.set(k);
//     lab::Both(c, sc, seed, [&] { return original(self, a); }, [&] { return h2::impl::NAME(self, k, a); });
#pragma once
#include <windows.h>
#include <cstdint>

namespace lab {

struct EaxThunk {
    uint8_t* code;
    explicit EaxThunk(uintptr_t original) {
        code = static_cast<uint8_t*>(VirtualAlloc(nullptr, 16, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        code[0] = 0xB8;                                                                   // mov eax, imm32
        *reinterpret_cast<uint32_t*>(code + 1) = 0;
        code[5] = 0xE9;                                                                   // jmp original
        *reinterpret_cast<int32_t*>(code + 6) = static_cast<int32_t>(original - (reinterpret_cast<uintptr_t>(code) + 10));
    }
    ~EaxThunk() { VirtualFree(code, 0, MEM_RELEASE); }
    EaxThunk(const EaxThunk&) = delete;
    EaxThunk& operator=(const EaxThunk&) = delete;
    void set(uint32_t eax) { *reinterpret_cast<uint32_t*>(code + 1) = eax; }
    template <class F> F as() const { return reinterpret_cast<F>(static_cast<void*>(code)); }
};

} // namespace lab
