// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "configuration.hpp"

std::istream& v4nishLoader::operator>>(std::istream& in, Action& action)
{
    std::string token;
    in >> token;

    if (boost::iequals(token, "load"))
    {
        action = Action::LOAD;
    }
    else if (boost::iequals(token, "unload"))
    {
        action = Action::UNLOAD;
    }
    else
    {
        in.setstate(std::ios_base::failbit);
    }
    return in;
}

// NOLINTBEGIN(cppcoreguidelines-pro-type-member-init)
v4nishLoader::Configuration::Configuration(const std::span<char *> args)
{
    boost::program_options::options_description options{"Configuration"};
    // clang-format off
    options.add_options()
      ("help", "Help screen")
#ifndef __clang__
      ("log-level", boost::program_options::value<boost::log::trivial::severity_level>(&this->_log_level)->default_value(boost::log::trivial::info), "Log level. Valid options are trace, debug, info, warning, error and fatal. Defaults to info.")
#endif
      ("action", boost::program_options::value<Action>(&this->_action)->required(), "Action. Valid options are LOAD and UNLOAD. Required.")
      ("device", boost::program_options::value<std::string>(&this->_device)->required(), "Device. Required.")
    ;
    // clang-format on

    boost::program_options::command_line_parser parser{
        static_cast<int>(args.size()), args.data()};
    parser.options(options).allow_unregistered().style(
        boost::program_options::command_line_style::allow_long |
        boost::program_options::command_line_style::allow_sticky |
        boost::program_options::command_line_style::long_allow_next);
    const boost::program_options::parsed_options parsed_options = parser.run();

    boost::program_options::variables_map vm;
    store(parsed_options, vm);

    this->_help = vm.contains("help");
    if (this->_help)
    {
        std::clog << "v4nish" << std::endl
                  << std::endl
                  << "Usage: v4nish [configuration]" << std::endl
                  << std::endl
                  << options << std::endl;
        std::exit(EXIT_SUCCESS); // NOLINT(concurrency-mt-unsafe)
    }

    notify(vm);

#ifdef __clang__
    boost::log::core::get()->set_filter(boost::log::trivial::severity >=
                                        boost::log::trivial::info);
#else
    boost::log::core::get()->set_filter(boost::log::trivial::severity >=
                                        this->_log_level);
#endif
}

// NOLINTEND(cppcoreguidelines-pro-type-member-init)

bool v4nishLoader::Configuration::get_help() const noexcept
{
    return this->_help;
}

boost::log::trivial::severity_level
    v4nishLoader::Configuration::get_log_level() const noexcept
{
    return this->_log_level;
}

v4nishLoader::Action v4nishLoader::Configuration::get_action() const noexcept
{
    return this->_action;
}

const std::string& v4nishLoader::Configuration::get_device() const noexcept
{
    return this->_device;
}
