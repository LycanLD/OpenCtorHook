# OpenCtorHook

Transparent & open-source faithful reimplimentation of `libctorHook.a.`
Collect instances passed to hooked constructors w/ support for applying or restoring hex patches through a compatible `MemoryPatch` implementation.

## Build

- Install Android NDK, compile `ConstructorHook.cpp` for `arm64-v8a` using C++17 and archive the resulting object. Include the matching KittyMemory headers. The final application must link implementations of `Tools::Hook`, `A64HookFunction`, `MemoryPatch`, and Android logging.

## Use

Include `ConstructorHook.hpp` and call `hookConstructor(target, instances)` with the constructor address and a `std::vector<void*>` to collect constructed instances. Patch helpers are declared in `ConstructorHook.hpp`.

## Credits
0xF4DED for original `libctorHook.a`

