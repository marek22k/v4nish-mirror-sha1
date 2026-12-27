# SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
#
# SPDX-License-Identifier: GPL-3.0-or-later

project(
    'v4nish',
    'cpp',
    version: '1.0.0',
    license: 'GPL-3.0-or-later',
    default_options: [
        'buildtype=release',
        'optimization=2',
        'strip=true',
        'warning_level=3',
        'werror=true',
        'cpp_std=gnu++26',
        'b_asneeded=true',
        'b_lto=true',
        'b_ndebug=if-release',
        'b_pie=true'
    ],
    meson_version: '>=1.10.0'
)

cpp_compiler = meson.get_compiler('cpp')
fs = import('fs')

loader_main_file = files('src/loader/main.cpp')
loader_sources = files(
    'src/loader/loader.cpp',
    'src/loader/loglevel.cpp',
    'src/loader/configuration.cpp',
    'src/loader/posix_wrapper.cpp'
)
loader_headers = files(
    'src/loader/loglevel.hpp',
    'src/loader/configuration.hpp',
    'src/loader/posix_wrapper.hpp'
)
tc_source = files(
    'src/tc/v4nish.c'
)
markdown_files = files(
    'README.md'
)
all_loader_sources = loader_main_file + loader_sources + loader_headers
all_sources = all_loader_sources + tc_source

if get_option('native')
    native_flags = ['-march=native', '-mtune=native']

    add_project_arguments(cpp_compiler.get_supported_arguments(native_flags), language: 'cpp')
endif

# see https://best.openssf.org/Compiler-Hardening-Guides/Compiler-Options-Hardening-Guide-for-C-and-C++.html
hardening_compiler_flags = [
    '-Wformat=2', # Strict printf/scanf format checks
    '-Wconversion', # Warnings for potentially lossy implicit conversions
    '-Wsign-conversion',
    '-Wtrampolines', # Warn about stack trampolines (conflicts with non‑executable stack)
    '-Wbidi-chars=any', # Enable warnings for possibly misleading Unicode bidirectional control characters
    '-fstrict-flex-arrays=3', # Flexible arrays can only be declared with [].
    '-fcf-protection=full', # Prevent certain attacks by enabling additional protection against unexpected control flow jumps. Minimal performance loss, as often implemented on the hardware side.
    '-mbranch-protection=standard'
]
add_project_arguments(cpp_compiler.get_supported_arguments(hardening_compiler_flags), language: 'cpp')

hardening_linker_flags = [
    '-Wl,-z,noexecstack', # Mark the stack in memory as non-executable
    '-Wl,-z,nodlopen', # Prevent loading this code via dlopen()
    '-Wl,-z,relro', # Make relocation data read‑only after startup
    '-Wl,-z,now' # Force the resolution of symbols from dynamic libraries at program startup
]
add_project_link_arguments(cpp_compiler.get_supported_link_arguments(hardening_linker_flags), language: 'cpp')

if get_option('debug')
    # see https://sourceware.org/bugzilla/show_bug.cgi?id=27375
    add_project_arguments(cpp_compiler.get_supported_arguments(['-gdwarf-4']), language: 'cpp')
endif

boost_dep = dependency('boost', modules: ['log', 'program_options'], required: true, include_type: 'system')
bpf_dep = dependency('libbpf', required: true, include_type: 'system')

clang = find_program('clang', required: true)
bpftool = find_program('bpftool', dirs: ['/usr/sbin'], required: true)
bpf_skeletons = []
clang_flags = [
    '-Wall', '-Werror', '-Wpedantic',
    '-Wformat=2', '-Wconversion', '-Wsign-conversion',
    '-fstrict-flex-arrays=3'
]
bpf_target = host_machine.endian() == 'little' ? 'bpfel' : 'bpfeb'

if not meson.is_cross_build()
    triple = run_command(clang, '-dumpmachine', check: true).stdout().strip()
    multiarch = triple.replace('-pc-', '-').replace('-unknown-', '-')
    arch_inc = '/usr/include' / multiarch

    if fs.is_dir(arch_inc)
        clang_flags += ['-idirafter', arch_inc]
    endif
endif

bpf_object = custom_target(
    input: tc_source,
    output: '@BASENAME@.bpf.o',
    depfile: '@BASENAME@.bpf.o.d',
    command: [
        clang,
        '-g', '-O2', '--target=' + bpf_target,
        '-mcpu=v3',
        '-MD', '-MF', '@DEPFILE@',
        '-c', '@INPUT@',
        '-o', '@OUTPUT@',
    ] + clang_flags,
)
bpf_skeleton = custom_target(
    input: bpf_object,
    build_subdir: 'bpf_skeletons/bpf_skeletons',
    output: '@BASENAME@.skel.h',
    capture: true,
    command: [
        bpftool,
        'gen',
        'skeleton',
        '@INPUT@'
    ]
)
bpf_skeleton_dep = declare_dependency(
    sources: bpf_skeleton
)

bpf_skeleton_inc_dir = include_directories('bpf_skeletons/', is_system: true)

clangformat = find_program('clang-format', required: false)
if clangformat.found()
    run_target('clangformat-for-tc', command: [
        clangformat,
        '-i',
        tc_source
    ])
endif

cppcheck = find_program('cppcheck', required: false)
if cppcheck.found()
    run_target('cppcheck', command: [
        cppcheck,
        # Do not check external libraries
        '--suppress=*:*/tins/*',
        '--suppress=*:*/boost/*',
        '--suppress=*:*/gtest/*',

        # Problems with detecting system libraries
        '--suppress=missingIncludeSystem',
        '--suppress=unmatchedSuppression',
        '--suppress=functionStatic',

        '--enable=warning,style,information,missingInclude',
        '--error-exitcode=1',
        '--check-level=exhaustive',
        '--inline-suppr',
        '--project=' + join_paths(meson.current_build_dir(), 'compile_commands.json')
    ])
endif

infer = find_program('infer', required: false)
if infer.found()
    run_target('infer', command: [
        infer,
        '--compilation-database',
        join_paths(meson.current_build_dir(), 'compile_commands.json'),
        '--fail-on-issue'
    ])
endif

flawfinder = find_program('flawfinder', required: false)
if flawfinder.found()
    run_target('flawfinder', command: [
        flawfinder,
        '--error-level=0',
        all_sources
    ])
endif

lizard = find_program('lizard', required: false)
if lizard.found()
    run_target('lizard', command: [
        lizard,
        '--CCN', '25',
        '--length', '400',
        '--arguments', '10',
        all_sources
    ])
endif

mdl = find_program('mdl', required: false)
if mdl.found()
    run_target('mdl', command: [
        mdl,
        markdown_files
    ])
endif

reuse = find_program('reuse', required: false)
if reuse.found()
    run_target('reuse-annotate', command: [
        reuse,
        'annotate',
        '--copyright', 'Marek Küthe <m.k@mk16.de>',
        '--license', 'GPL-3.0-or-later',
        '--year', '2026',
        '--copyright-prefix', 'spdx-string-c',
        '--merge-copyrights',
        '--recursive',
        '--skip-unrecognised',
        meson.current_source_dir()
    ])
    run_target('reuse-download', command: [
        reuse,
        'download',
        '--all'
    ])
    run_target('reuse-lint', command: [
        reuse,
        'lint'
    ])
endif

if get_option('install_systemd_unit')
    install_data(
        'systemd/v4nish@.service',
        install_dir: 'lib/systemd/system'
    )
endif

deps = [boost_dep, bpf_dep]

executable(
    'v4nish',
    loader_sources + loader_main_file,
    dependencies: deps + bpf_skeleton_dep,
    include_directories: bpf_skeleton_inc_dir,
    install : true
)
