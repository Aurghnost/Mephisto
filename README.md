
# Mephisto Game Engine

C++ toy game engine with a learning goal and amateur game production. 

For the moment, used technologies are :
- C++26 (needed for types reflection)
- XCB for X11
- Vulkan
- GCC and Make for compiling

# Compiling and running

## Compile

```bash
make
```

## Run a demo

```bash
make demo DEMO=demo_name
```

**Exemple:**
```bash
make demo DEMO=window_handling
```

## Run the tests

```bash
make test
```

## Release version

Just add the `BUILD=release` symbol to the make command, e.g.:

```bash
make BUILD=release
```
