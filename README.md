# RVM: Register-Based Virtual Machine

RVM stands for `register-based-virtual-machine`. It's features are:
- [x] Fully Working VM (**TODO:** For now, limited instruction set. Expand later)
- [x] Disassembler
- [ ] Assembler
- [ ] Top-level programming language
- [ ] Compiler optimisations

## Quick Start

> [!NOTE]
> The [`build.zsh`](./build.zsh) file was created specifically for my case, where I have proper `PATH` declarations in `~/.zshrc`, and a `homebrew` environment. It will probably not fit your case. See `tip` below.

---

> [!TIP]
> If you're not on macOS, you should configure the [`build.zsh`](./build.zsh) to match your environment.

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
