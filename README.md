# RVM: Register-Based Virtual Machine

RVM stands for `register-based-virtual-machine`. It's features are:
- [x] Fully Working VM (**TODO:** For now, limited instruction set. Expand later)
- [x] Disassembler
- [ ] Assembler
- [ ] Top-level programming language
- [ ] Compiler optimisations

## Quick Start

### MacOS

```console
$ ./build.zsh
[... output]
```

### Linux, with [dependencies](#dependencies)

```console
$ ./build.zsh
[... output]
```

### Base Linux

```console
$ cc -o rvm main.c
$ ./rvm
[... output]
```

### Windows (untested)

```console
$ gcc -o rvm.exe main.c
$ ./rvm.exe
[... output]
```

## Dependencies

* `clang`
* `zsh`
* **FILE** `~/.zshrc`
