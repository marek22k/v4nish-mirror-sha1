<!--
SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>

SPDX-License-Identifier: GPL-3.0-or-later
-->

# v4nish

An eBPF program with a loader that registers a TC hook (BPF_TCX_INGRESS) on an interface, which drops IPv4 traffic.

## Usage

```
v4nish

Usage: v4nish [configuration]

Configuration:
  --help                  Help screen
  --log-level arg (=info) Log level. Valid options are trace, debug, info, 
                          warning, error and fatal. Defaults to info.
  --action arg            Action. Valid options are LOAD and UNLOAD. Required.
  --device arg            Device. Required.
```

## Debian

Required packages:

- bpftool
- clang
- libbpf-dev

```
sudo apt-get -y install bpftool clang libbpf-dev
```

```
export PATH="$PATH:/usr/sbin" # for bpftool
make
```
