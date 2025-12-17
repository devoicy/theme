PHP_ARG_ENABLE(theme, whether to enable theme support,
[ --enable-theme   Enable theme support])

if test "$PHP_THEME" != "no"; then
  PHP_NEW_EXTENSION(theme, theme.c, $ext_shared)
fi