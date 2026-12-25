project('singularity-database', 'c',
  version: '0.1.0',
  meson_version: '>= 0.59.0'
)

i18n = import('i18n')
add_project_arguments('-DGETTEXT_PACKAGE="singularity-database"', language: 'c')
subdir('po')

foundation_binary = get_option('foundation_binary')

if get_option('legacy_vala')
  add_languages('vala', native: false)
  add_project_arguments('-w', language: 'c')
  add_project_arguments(['--vapidir=' + meson.current_source_dir() / 'legacy' / 'vapi'], language: 'vala')

  cc          = meson.get_compiler('c')
  gee_dep     = dependency('gee-0.8')
  gio_dep     = dependency('gio-2.0')
  gio_unix_dep = dependency('gio-unix-2.0')
  json_dep    = dependency('json-glib-1.0')
  sqlite_dep  = dependency('sqlite3')
  xml_dep     = dependency('libxml-2.0')
  zlib_dep    = dependency('zlib')
  secret_dep  = dependency('libsecret-1')
  cairo_dep   = dependency('cairo')
  pango_dep   = dependency('pangocairo')
  pixbuf_dep  = dependency('gdk-pixbuf-2.0')
  math_dep    = cc.find_library('m')
  nettle_dep  = dependency('nettle')

  gtk_dep = dependency('sit-1')
  gtksource_dep = dependency('gtksourceview-5')
  libsingularity_dep = dependency('singularity-1.0',
    fallback: ['libsingularity', 'libsingularity_dep']
  )

  if not meson.is_subproject() and libsingularity_dep.type_name() == 'internal'
    libsingularity_vapi_dir = join_paths(meson.project_build_root(), 'subprojects', 'libsingularity')
    add_project_arguments(['--vapidir=' + libsingularity_vapi_dir], language: 'vala')
  endif

  core_deps = [gee_dep, gio_dep, gio_unix_dep, json_dep, sqlite_dep, xml_dep, zlib_dep, math_dep, nettle_dep]

  model = files(
    'legacy/src/model/value.vala',
    'legacy/src/model/sql.vala',
    'legacy/src/model/format.vala',
    'legacy/src/model/schema.vala',
    'legacy/src/model/meta.vala',
    'legacy/src/model/database.vala',
    'legacy/src/model/query.vala',
    'legacy/src/model/recordset.vala',
    'legacy/src/model/objects.vala',
    'legacy/src/model/templates.vala',
    'legacy/src/model/crypt.vala',
    'legacy/src/model/crypt_vfs.c',
    'legacy/src/model/locks.vala',
    'legacy/src/model/repair.vala',
    'legacy/src/model/access_sql.vala',
    'legacy/src/model/sql_access.vala',
    'legacy/src/model/query_engine.vala',
    'legacy/src/model/input_mask.vala',
    'legacy/src/model/links.vala',
    'legacy/src/model/analysis.vala',
    'legacy/src/script/value.vala',
    'legacy/src/script/lexer.vala',
    'legacy/src/script/ast.vala',
    'legacy/src/script/parser.vala',
    'legacy/src/script/interp.vala',
    'legacy/src/script/format.vala',
    'legacy/src/script/builtins.vala',
    'legacy/src/script/objects.vala',
    'legacy/src/script/dao.vala',
    'legacy/src/script/macros.vala',
  )

  io = files(
    'legacy/src/io/zip.vala',
    'legacy/src/io/csv.vala',
    'legacy/src/io/xlsx.vala',
    'legacy/src/io/json_io.vala',
    'legacy/src/io/sql_dump.vala',
    'legacy/src/io/mdb.vala',
    'legacy/src/io/access_text.vala',
    'legacy/src/io/transfer.vala',
    'legacy/src/io/report_export.vala',
    'legacy/src/io/data_export.vala',
    'legacy/src/io/access_import.vala',
    'legacy/src/io/office_crypt.vala',
    'legacy/src/io/office_aes.c',
  )

  remote = files(
    'legacy/src/remote/engine.vala',
    'legacy/src/remote/pg.vala',
    'legacy/src/remote/mysql.vala',
    'legacy/src/remote/sqlite_engine.vala',
    'legacy/src/remote/client.vala',
    'legacy/src/remote/server_links.vala',
  )

  report_engine = files(
    'legacy/src/model/report.vala',
    'legacy/src/model/chart.vala',
    'legacy/src/model/report_banded.vala',
  )

  server_test_deps = []

  tests = {
    'schema': 'legacy/tests/schema_test.vala',
    'query': 'legacy/tests/query_test.vala',
    'io': 'legacy/tests/io_test.vala',
    'report': 'legacy/tests/report_test.vala',
    'mdb': 'legacy/tests/mdb_test.vala',
    'pg': 'legacy/tests/pg_test.vala',
    'mysql': 'legacy/tests/mysql_test.vala',
    'client': 'legacy/tests/client_test.vala',
    'accesstext': 'legacy/tests/accesstext_test.vala',
    'crypt': 'legacy/tests/crypt_test.vala',
    'script': 'legacy/tests/script_test.vala',
  }

  foreach name, src : tests
    t = executable('database-' + name + '-test',
      model + io + remote + report_engine + files(src),
      dependencies: core_deps + [cairo_dep, pango_dep, pixbuf_dep],
      vala_args: ['--pkg', 'zlib'],
    )
    test(name, t, timeout: 120)
    server_test_deps += t
  endforeach

  test('servers', find_program('legacy/tests/run-server-tests.sh'),
    args: [meson.current_build_dir()],
    depends: server_test_deps,
    timeout: 1500,
    suite: 'servers',
    is_parallel: false,
  )

  gnome = import('gnome')
  resources = gnome.compile_resources(
    'singularity-database-resources',
    'resources/dev.sinty.database.gresource.xml',
    source_dir: meson.current_source_dir() / 'data' / 'icons',
  )

  ui = files(
    'legacy/src/ui/app.vala',
    'legacy/src/ui/widgets.vala',
    'legacy/src/ui/window.vala',
    'legacy/src/ui/agent_intents.vala',
    'legacy/src/ui/live_db.vala',
    'legacy/src/ui/welcome.vala',
    'legacy/src/ui/datasheet.vala',
    'legacy/src/ui/table_page.vala',
    'legacy/src/ui/designer.vala',
    'legacy/src/ui/relationships.vala',
    'legacy/src/ui/query_page.vala',
    'legacy/src/ui/sql_editor.vala',
    'legacy/src/ui/form_page.vala',
    'legacy/src/ui/report_page.vala',
    'legacy/src/ui/boards.vala',
    'legacy/src/ui/dialogs.vala',
    'legacy/src/ui/transfer_dialogs.vala',
    'legacy/src/ui/search_provider.vala',
    'legacy/src/ui/secrets.vala',
    'legacy/src/ui/result_grid.vala',
    'legacy/src/ui/connection_dialog.vala',
    'legacy/src/ui/client_window.vala',
    'legacy/src/ui/client_tabs.vala',
    'legacy/src/ui/client_dialogs.vala',
    'legacy/src/ui/automation.vala',
    'legacy/src/ui/automation_pages.vala',
    'legacy/src/ui/form_view.vala',
    'legacy/src/ui/form_designer.vala',
    'legacy/src/ui/report_designer.vala',
    'legacy/src/ui/tools_dialogs.vala',
  )

  executable('singularity-database',
    model + io + remote + report_engine + ui + [resources],
    dependencies: core_deps + [gtk_dep, gtksource_dep, cairo_dep, pango_dep, pixbuf_dep, libsingularity_dep, secret_dep],
    vala_args: ['--pkg', 'zlib'],
    install: true
  )
elif foundation_binary == ''
  foundationc = find_program('foundationc')
  run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'singularity-database', check: true)
  custom_target('singularity-database',
    output: 'singularity-database',
    command: [foundationc, 'build', meson.current_source_dir() / 'singularity-database',
              '--backend', 'llvm', '--native-link', 'sinty-system-core', '-o', '@OUTPUT@'],
    build_always_stale: true,
    build_by_default: true,
    install: true,
    install_dir: get_option('bindir')
  )
  test('engine', foundationc,
    args: ['test', meson.current_source_dir() / 'singularity-database', '--backend', 'llvm'],
    timeout: 1500,
    is_parallel: false,
  )
  test('servers', find_program('singularity-database/tests/run-server-tests.sh'),
    args: [foundationc, 'test', meson.current_source_dir() / 'singularity-database', '--backend', 'llvm'],
    timeout: 1500,
    suite: 'servers',
    is_parallel: false,
  )
else
  install_data(foundation_binary,
    rename: 'singularity-database',
    install_mode: 'rwxr-xr-x',
    install_dir: get_option('bindir')
  )
endif

if not get_option('legacy_vala')
  install_subdir('data/icons/symbolic',
    install_dir: get_option('datadir') / 'singularity-database' / 'icons' / 'hicolor' / 'scalable' / 'actions',
    strip_directory: true
  )
  install_data('data/icons/lang/sdb-basic.lang',
    install_dir: get_option('datadir') / 'singularity-database' / 'language-specs'
  )
endif

install_data('data/dev.sinty.database.desktop',
  install_dir: get_option('datadir') / 'applications'
)
install_data('data/dev.sinty.database.gschema.xml',
  install_dir: get_option('datadir') / 'glib-2.0' / 'schemas'
)
install_data('data/dev.sinty.database.json',
  install_dir: get_option('datadir') / 'singularity' / 'app-settings'
)
install_data('data/dev.sinty.database.mime.xml',
  rename: 'dev.sinty.database.xml',
  install_dir: get_option('datadir') / 'mime' / 'packages'
)
install_data('data/dev.sinty.database.open.ini',
  install_dir: get_option('datadir') / 'singularity' / 'files-actions'
)
install_data('data/dev.sinty.database.search-provider.ini',
  rename: 'dev.sinty.database.ini',
  install_dir: get_option('datadir') / 'singularity' / 'search-providers'
)
configure_file(
  input: 'data/dev.sinty.database.service.in',
  output: 'dev.sinty.database.service',
  configuration: {'bindir': get_option('prefix') / get_option('bindir')},
  install_dir: get_option('datadir') / 'dbus-1' / 'services'
)
install_data('data/icons/dev.sinty.database.svg',
  install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
)

iride = find_program('iride', required: get_option('iride'))
if iride.found()
  custom_target('iride-icon',
    input: 'data/icons/iride/iride.json',
    output: 'dev.sinty.database.iride',
    depend_files: files(
      'data/icons/iride/layers/000.svg',
      'data/icons/iride/layers/001.svg',
      'data/icons/iride/layers/002.svg',
      'data/icons/iride/layers/003.svg',
      'data/icons/iride/layers/004.svg',
      'data/icons/iride/layers/005.svg',
      'data/icons/iride/layers/006.svg',
      'data/icons/iride/layers/007.svg',
      'data/icons/iride/layers/008.svg',
      'data/icons/iride/layers/009.svg',
      'data/icons/iride/layers/010.svg',
      'data/icons/iride/layers/011.svg',
      'data/icons/iride/layers/012.svg',
      'data/icons/iride/layers/013.svg',
      'data/icons/iride/layers/014.svg',
      'data/icons/iride/layers/015.svg',
      'data/icons/iride/layers/016.svg',
      'data/icons/iride/layers/017.svg',
      'data/icons/iride/layers/018.svg',
    ),
    command: [iride, 'build', meson.current_source_dir() / 'data' / 'icons' / 'iride', '@OUTPUT@'],
    install: true,
    install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
  )
endif

install_data('data/capabilities/dev.sinty.Collab.Database1.ini',
  install_dir: get_option('datadir') / 'singularity' / 'capabilities')

install_subdir('guide/C',
  install_dir: get_option('datadir') / 'singularity' / 'help'
)
