project(
    'zinnia-utils',
    'c',
    license: 'BSD-3-Clause',
    version: '0.1.0',
    meson_version: '>=1.6.0',
    default_options: [
        'c_std=gnu23',
        'werror=true',
        'warning_level=2',
        'strip=true',
    ],
)

subdir('src')

install_data(
    'extras/dinit.d/devd',
    install_dir: get_option('sysconfdir') / 'dinit.d',
)
