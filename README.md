
# Mephisto Game Engine

C++ toy game engine with a learning goal and amateur game production. 

For the moment, used technologies are :
- C++26 (needed for types reflection)
- XCB for X11
- Vulkan
- GCC and Make for compiling
- Agner Fog's math libraries, realizing computing optimizations through SIMD, SSE and AVX instructions

# Compiling and running

## Debug version

To compile only :
```bash
make
```

To compile and run :
```bash
make run
```

## Tests

```bash
make test
```

## Release version

```bash
make run BUILD=release
```

