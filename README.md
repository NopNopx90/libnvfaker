# libnvfaker

This library overrides a few functions used by router firmware binary upnpd so we can emulate binary without the real device environment.
I ran the binary with below command without libnvram binary and it used to exit silently.
## running without libnvfaker

```bash
sudo chroot . /usr/bin/env QEMU_LD_PREFIX=. LD_LIBRARY_PATH=/lib:/usr/lib:/usr/local/lib ./qemu-arm-static -strace /usr/sbin/upnpd -f
```

and i got below error when i saw strace logs:

* Binary trying to read nvram values that dont exist

```text
shmget(287454032,524288,438,0,0,1060827444) = -1 errno=2 (No such file or directory)
5379 set_robust_list(1055219296,12,-1220506742,1055240924,0,1073738864) = -1 errno=38 (Function not implemented)
```

* daemon tries to join multicast groups and bind router lan interfaces which usually fails or just hangs when running inside local testing setup

* daemon forking:

```text
5407 setsid() = 5407
```

so i wrote this code to give fake NVRAM with key-value and block daemon() to keep processes in foreground and to bind() calls to `0.0.0.0` for local testing.

---

## Build

```bash
arm-linux-gnueabi-gcc -shared -fPIC -o libfaker.so nvram_faker.c
```

---

## Usage (LD_PRELOAD)

then you can use ld preload to use this lib.

example:

```bash
sudo chroot . /usr/bin/env QEMU_LD_PREFIX=. LD_LIBRARY_PATH=/lib:/usr/lib:/usr/local/lib LD_PRELOAD=/libfaker.so ./qemu-arm-static /usr/sbin/upnpd -f
```
