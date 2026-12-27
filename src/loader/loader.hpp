// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef LOADER_HPP
#define LOADER_HPP

#include <array>
#include <string_view>
#include <system_error>
#include <stdexcept>
#include <cerrno>
#include <boost/log/trivial.hpp>
#include <boost/scope/unique_fd.hpp>
#include <bpf/bpf.h>
#include <bpf/libbpf.h>
#include <unistd.h>
#include <bpf_skeletons/v4nish.bpf.skel.h>

namespace v4nishLoader::loader
{
    constexpr std::string V4NISH_BPF_PROGRAM_NAME = "v4nish";
    void load(const int if_index);
    void unload(const int if_index);
} // namespace v4nishLoader::loader

#endif
