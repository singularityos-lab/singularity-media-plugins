project('singularity-media-plugins', 'c',
  version: '0.1.0',
  meson_version: '>= 0.60.0'
)

i18n = import('i18n')
add_project_arguments('-DGETTEXT_PACKAGE="singularity-media-plugins"', language: 'c')
subdir('po')

app_plugins_dir = get_option('libdir') / 'singularity' / 'app-plugins'

if get_option('legacy_vala')
  add_languages('vala', native: false)
  add_project_arguments('-w', language: 'c')

  gee_dep  = dependency('gee-0.8')
  gio_dep  = dependency('gio-2.0')
  json_dep = dependency('json-glib-1.0')
  soup_dep = dependency('libsoup-3.0')
  peas_dep = dependency('libpeas-2')
  xml_dep  = dependency('libxml-2.0')
  gtk_dep  = dependency('sit-1')

  libsingularity_dep = dependency('singularity-1.0',
    fallback: ['libsingularity', 'libsingularity_dep']
  )

  if not meson.is_subproject() and libsingularity_dep.type_name() == 'internal'
    libsingularity_vapi_dir = join_paths(meson.project_build_root(), 'subprojects', 'libsingularity')
    add_project_arguments(['--vapidir=' + libsingularity_vapi_dir], language: 'vala')
  endif

  m_dep = meson.get_compiler('c').find_library('m', required: false)
  plugin_deps = [gee_dep, gio_dep, json_dep, soup_dep, peas_dep, gtk_dep, m_dep, libsingularity_dep]
  app_plugins_dir = get_option('libdir') / 'singularity' / 'app-plugins'

  subdir('legacy/jellyfin')
  subdir('legacy/subsonic')
  subdir('legacy/listenbrainz')
  subdir('legacy/lrclib')
  subdir('legacy/musicbrainz')
  subdir('legacy/spotify')
  subdir('legacy/nextcloud')
  subdir('legacy/dlna')
  subdir('legacy/librespot')
  subdir('legacy/videos')

  media_plugins_test = executable('media-plugins-test',
    files('legacy/tests/main.vala', 'legacy/tests/mock.vala', 'legacy/tests/jellyfin_test.vala', 'legacy/tests/subsonic_test.vala', 'legacy/tests/metadata_test.vala', 'legacy/tests/spotify_test.vala', 'legacy/tests/servers_test.vala', 'legacy/tests/librespot_test.vala',
          'legacy/jellyfin/jellyfin_source.vala', 'legacy/subsonic/subsonic_source.vala',
          'legacy/listenbrainz/listenbrainz_source.vala', 'legacy/lrclib/lrclib_source.vala', 'legacy/musicbrainz/musicbrainz_source.vala',
          'legacy/spotify/spotify_source.vala', 'legacy/nextcloud/nextcloud_source.vala', 'legacy/dlna/dlna_source.vala',
          'legacy/librespot/librespot_source.vala') + [librespot_config],
    dependencies: plugin_deps + [xml_dep],
    vala_args: ['--pkg', 'posix'],
  )
  test('media-plugins', media_plugins_test, env: ['GIO_USE_PROXY_RESOLVER=dummy', 'GSETTINGS_BACKEND=memory'])

  videos_plugins_test = executable('videos-plugins-test',
    videos_test_sources + files('legacy/jellyfin/jellyfin_source.vala', 'legacy/dlna/dlna_source.vala', 'legacy/tests/mock.vala'),
    dependencies: video_deps, vala_args: video_args)
  test('videos-plugins', videos_plugins_test, env: ['GIO_USE_PROXY_RESOLVER=dummy', 'GSETTINGS_BACKEND=memory', 'VIDEOS_FIXTURES=' + meson.current_source_dir() / 'videos' / 'tests' / 'fixtures'])

  executable('videos-live-probe',
    videos_probe_sources + files('legacy/tests/mock.vala'),
    dependencies: video_deps, vala_args: video_args)
else
  foundation_plugins = get_option('foundation_plugins')
  plugins = [
    ['media-jellyfin', 'jellyfin', 'jellyfin.plugin', 'common/jellyfin'],
    ['media-subsonic', 'subsonic', 'subsonic.plugin', 'music/subsonic'],
    ['media-listenbrainz', 'listenbrainz', 'listenbrainz.plugin', 'music/listenbrainz'],
    ['media-lrclib', 'lrclib', 'lrclib.plugin', 'music/lrclib'],
    ['media-musicbrainz', 'musicbrainz', 'musicbrainz.plugin', 'music/musicbrainz'],
    ['media-spotify', 'spotify', 'spotify.plugin', 'music/spotify'],
    ['media-nextcloud', 'nextcloud', 'nextcloud.plugin', 'music/nextcloud'],
    ['media-dlna', 'dlna', 'dlna.plugin', 'common/dlna'],
    ['media-librespot', 'librespot', 'librespot.plugin', 'music/librespot'],
    ['videos-youtube', 'videos/youtube', 'youtube.plugin', 'videos/youtube'],
    ['videos-peertube', 'videos/peertube', 'peertube.plugin', 'videos/peertube'],
    ['videos-nextcloud', 'videos/nextcloud', 'nextcloud-videos.plugin', 'videos/nextcloud'],
  ]

  foreach plugin : plugins
    if foundation_plugins == ''
      bundle = custom_target(plugin[0] + '-bundle',
        output: plugin[0] + '-bundle',
        command: [find_program('foundationc'), 'build-library', meson.current_source_dir() / plugin[1],
                  '--backend', 'llvm', '--kind', 'shared', '-o', '@OUTPUT@'],
        build_always_stale: true
      )
      custom_target(plugin[0] + '-module',
        input: bundle,
        output: 'lib' + plugin[0] + '.so',
        command: ['cp', '@INPUT@' / 'lib' / 'lib' + plugin[0] + '.so', '@OUTPUT@'],
        build_by_default: true,
        install: true,
        install_dir: app_plugins_dir / plugin[3]
      )
    else
      install_data(foundation_plugins / 'lib' + plugin[0] + '.so',
        install_mode: 'rwxr-xr-x',
        install_dir: app_plugins_dir / plugin[3]
      )
    endif
    install_data(plugin[1] / plugin[2], install_dir: app_plugins_dir / plugin[3])
  endforeach

  if foundation_plugins == ''
    custom_target('videos-test-embed-bundle',
      output: 'videos-test-embed-bundle',
      command: [find_program('foundationc'), 'build-library', meson.current_source_dir() / 'videos' / 'tests',
                '--backend', 'llvm', '--kind', 'shared', '-o', '@OUTPUT@'],
      build_always_stale: true,
      build_by_default: false
    )
  endif

  librespot_opt = get_option('librespot')
  cargo = find_program('cargo', required: false)
  if not librespot_opt.disabled() and cargo.found()
    custom_target('librespot-bin',
      output: 'librespot',
      command: [files('librespot/build-librespot.sh'), '@OUTPUT@', meson.current_build_dir() / 'cargo', '0.8.0'],
      build_by_default: true,
      console: true,
      install: true,
      install_dir: get_option('libexecdir') / 'singularity'
    )
  elif librespot_opt.enabled()
    error('cargo is needed to build librespot')
  endif
endif

install_data('data/icons/singularity-lyrics.svg',
  install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps')

iride = find_program('iride', required: get_option('iride'))
if iride.found()
  custom_target('iride-icon',
    input: 'data/icons/iride/iride.json',
    output: 'singularity-lyrics.iride',
    depend_files: files(
      'data/icons/iride/layers/000.svg',
      'data/icons/iride/layers/001.svg',
      'data/icons/iride/layers/parte-0.svg',
      'data/icons/iride/layers/parte-1.svg',
      'data/icons/iride/layers/parte-2.svg',
      'data/icons/iride/layers/parte-3.svg',
      'data/icons/iride/layers/parte-4.svg',
    ),
    command: [iride, 'build', meson.current_source_dir() / 'data' / 'icons' / 'iride', '@OUTPUT@'],
    install: true,
    install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
  )
endif
