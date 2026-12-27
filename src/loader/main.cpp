// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include <iostream>
#include <limits>
#include <span>
#include <stdexcept>
#include <cstdint>
#include <cstdlib>
#include <boost/log/trivial.hpp>
#include <boost/version.hpp>
#include "configuration.hpp"
#include "loader.hpp"
#include "posix_wrapper.hpp"

int main(int argc, char * argv[]) // NOLINT(bugprone-exception-escape)
{
    try
    {
        const auto args = std::span(argv, static_cast<std::size_t>(argc));

        const v4nishLoader::Configuration config(args);
        const auto& action = config.get_action();
        const auto& device = config.get_device();

        BOOST_LOG_TRIVIAL(info)
            << "Boost version (compile time): " << (BOOST_VERSION / 100'000)
            << "." << (BOOST_VERSION / 100 % 1000) << "."
            << (BOOST_VERSION % 100);

        BOOST_LOG_TRIVIAL(info)
            << "libbpf version (compile time): " << LIBBPF_MAJOR_VERSION << "."
            << LIBBPF_MINOR_VERSION;

        const auto if_index = PosixWrapper::if_nametoindex(device);
        if (if_index > std::numeric_limits<int>::max())
        {
            throw std::runtime_error("Interface index too big.");
        }
        switch (action)
        {
            case v4nishLoader::Action::LOAD:
            {
                v4nishLoader::loader::load(static_cast<int>(if_index));
                break;
            }
            case v4nishLoader::Action::UNLOAD:
            {
                v4nishLoader::loader::unload(static_cast<int>(if_index));
                break;
            }
            default:
            {
                throw std::invalid_argument("No action given.");
            }
        }
    }
    catch (const std::exception& e)
    {
        BOOST_LOG_TRIVIAL(fatal) << "Error: " << e.what() << std::endl
                                 << "Exit program.";
        std::exit(EXIT_FAILURE); // NOLINT(concurrency-mt-unsafe)
    }
    catch (...)
    {
        BOOST_LOG_TRIVIAL(fatal) << "Unknown error caught." << std::endl
                                 << "Exit program.";
        std::exit(EXIT_FAILURE); // NOLINT(concurrency-mt-unsafe)
    }
    return EXIT_SUCCESS;
}
