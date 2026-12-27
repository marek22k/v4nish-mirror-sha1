// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "loader.hpp"

void v4nishLoader::loader::load(const int if_index)
{
    const std::unique_ptr<v4nish_bpf, decltype(&v4nish_bpf__destroy)> skeleton(
        v4nish_bpf__open_and_load(), &v4nish_bpf__destroy);
    if (skeleton == nullptr)
    {
        throw std::system_error(
            errno, std::generic_category(), "bpf__open_and_load failed.");
    }
    const auto * program = skeleton->progs.v4nish;
    if (std::string_view(bpf_program__name(program)) != V4NISH_BPF_PROGRAM_NAME)
    {
        throw std::runtime_error("Wrong program loaded.");
    }
    const int prog_fd = bpf_program__fd(program);

    if (bpf_prog_attach(prog_fd, if_index, BPF_TCX_INGRESS, 0) < 0)
    {
        throw std::system_error(
            errno, std::generic_category(), "bpf_prog_attach failed.");
    }
    BOOST_LOG_TRIVIAL(info) << "Program attached.";
}

void v4nishLoader::loader::unload(const int if_index)
{
    std::array<std::uint32_t, 64 /* BPF_MPROG_MAX */> prog_ids{};
    std::uint32_t prog_ids_count = prog_ids.size();
    if (bpf_prog_query(static_cast<int>(if_index),
                       BPF_TCX_INGRESS,
                       0,
                       nullptr,
                       prog_ids.data(),
                       &prog_ids_count) < 0)
    {
        throw std::system_error(
            errno, std::generic_category(), "bpf_prog_query failed.");
    }
    for (std::uint32_t index = 0; index < prog_ids_count; index++)
    {
        try
        {
            const boost::scope::unique_fd prog_fd(
                bpf_prog_get_fd_by_id(prog_ids.at(index)));
            if (!prog_fd)
            {
                throw std::system_error(errno,
                                        std::generic_category(),
                                        "bpf_prog_get_fd_by_id failed.");
            }

            bpf_prog_info info{};
            std::uint32_t len_of_prog_info = sizeof(info);
            if (bpf_obj_get_info_by_fd(
                    prog_fd.get(), &info, &len_of_prog_info) < 0)
            {
                throw std::system_error(errno,
                                        std::generic_category(),
                                        "bpf_obj_get_info_by_fd failed.");
            }

            if (std::string_view(std::data(info.name)) ==
                V4NISH_BPF_PROGRAM_NAME)
            {
                if (bpf_prog_detach2(prog_fd.get(), if_index, BPF_TCX_INGRESS) <
                    0)
                {
                    throw std::system_error(errno,
                                            std::generic_category(),
                                            "bpf_prog_detach2 failed.");
                }
                BOOST_LOG_TRIVIAL(info)
                    << "Program #" << info.id << " detached.";
            }
        }
        catch (const std::system_error& e)
        {
            BOOST_LOG_TRIVIAL(error) << "Error: " << e.what();
        }
    }
}
