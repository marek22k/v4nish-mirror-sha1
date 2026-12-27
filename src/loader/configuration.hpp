// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef CONFIGURATION_HPP
#define CONFIGURATION_HPP

#include <iostream>
#include <span>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <boost/algorithm/string.hpp>
#include <boost/program_options.hpp>
#include "loglevel.hpp"

namespace v4nishLoader
{

    enum class Action
    {
        LOAD,
        UNLOAD
    };

    std::istream& operator>>(std::istream& in, Action& action);

    class Configuration
    {
        public:
            explicit Configuration(const std::span<char *> args);

            [[nodiscard]] bool get_help() const noexcept;
            [[nodiscard]] boost::log::trivial::severity_level
                get_log_level() const noexcept;
            [[nodiscard]] Action get_action() const noexcept;
            [[nodiscard]] const std::string& get_device() const noexcept;

            void apply_log_level() const;

        private:
            bool _help;
            boost::log::trivial::severity_level _log_level;
            Action _action;
            std::string _device;
    };

}; // namespace v4nishLoader

#endif
