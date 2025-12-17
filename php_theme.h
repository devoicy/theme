#ifndef PHP_THEME_H
#define PHP_THEME_H

extern zend_module_entry theme_module_entry;
#define phpext_theme_ptr &theme_module_entry

#define PHP_THEME_VERSION "0.1"

#ifdef ZTS
#include "TSRM.h"
#endif

PHP_MINIT_FUNCTION(theme);
PHP_MSHUTDOWN_FUNCTION(theme);
PHP_RINIT_FUNCTION(theme);
PHP_RSHUTDOWN_FUNCTION(theme);
PHP_MINFO_FUNCTION(theme);

PHP_FUNCTION(theme_render);

#endif /* PHP_THEME_H */