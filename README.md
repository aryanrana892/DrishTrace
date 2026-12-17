## Project Information

Project Name: DrishTrace

Developer: Aryan Rana

Language: C, python

Category: OSINT

Repository: https://github.com/aryanrana892/DrishTrace

# DrishTrace ☠️

A stealthy, ultra-high-speed **Multi-Threaded OSINT Username Reconnaissance Tool** built in **C Language** using `libcurl` and `pthreads` for **Kali Linux, Termux, macOS, and Windows**. Traces digital footprints across **700+ verified websites** including Instagram, Snapchat, GitHub, Reddit, and more.

**Author:** Aryan Rana  
**GitHub:** https://github.com

---

### ✨ Features
- **Ultra-High-Speed Engine:** Uses 20 concurrent threads to trace 700+ sites in seconds.
- **Auto-Updating Database:** Includes `update_sites.py` to fetch 700+ verified OSINT targets.
- **Auto-Save Reports:** Saves all discovered profile links to `<username>_results.txt`.
- **Cross-Platform:** Works seamlessly on Linux, Android (Termux), macOS, and Windows.

---

### 🐧 Installation & Usage (Kali Linux - Root)
```bash
$ apt update && apt install -y git gcc libcurl4-openssl-dev python3
$ git clone https://github.com/aryanrana892/DrishTrace.git
$ cd DrishTrace
$ python3 update_sites.py
$ gcc drishtrace.c -o drishtrace -lcurl -pthread
$ ./drishtrace
```

### 📱 Installation & Usage (Termux - Android)
```bash
$ pkg update && pkg upgrade -y
$ pkg install -y git clang libcurl python
$ git clone https://github.com/aryanrana892/DrishTrace.git
$ cd DrishTrace
$ python update_sites.py
$ clang drishtrace.c -o drishtrace -lcurl -pthread
$ ./drishtrace
```

### 🍎 Installation & Usage (macOS - Zsh)
```zsh
% brew install gcc curl python3
% git clone https://github.com/aryanrana892/DrishTrace.git
% cd DrishTrace
% python3 update_sites.py
% gcc drishtrace.c -o drishtrace -lcurl -pthread
% ./drishtrace
```

### 🪟 Installation & Usage (Windows - MSYS2 MinGW64)
*(Install MSYS2 from msys2.org, open the **MSYS2 MINGW64** terminal, and run)*:
```bat
> pacman -Syu --noconfirm
> pacman -S --noconfirm git mingw-w64-x86_64-gcc mingw-w64-x86_64-curl python
> git clone https://github.com/aryanrana892/DrishTrace.git
> cd DrishTrace
> python update_sites.py
> gcc drishtrace.c -o drishtrace.exe -lcurl -pthread
> ./drishtrace.exe

```

---
*Made by: Aryan Rana*
