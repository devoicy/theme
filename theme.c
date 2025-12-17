#include "php.h"
#include "ext/standard/php_string.h"
#include "ext/standard/html.h"
#include "Zend/zend_smart_str.h"

// --- ULTRA FAST LOOKUP: ZERO ALLOC ---
static zval *get_val_ultra(zval *variables, const char *name, size_t len) {
    if (UNEXPECTED(Z_TYPE_P(variables) != IS_ARRAY)) return NULL;

    const char *dot = memchr(name, '.', len);
    if (dot) {
        // Handle nested user.name
        zval *sub = zend_hash_str_find(Z_ARRVAL_P(variables), name, dot - name);
        if (sub && Z_TYPE_P(sub) == IS_ARRAY) {
            return get_val_ultra(sub, dot + 1, len - (dot - name) - 1);
        }
        return NULL;
    }
    return zend_hash_str_find(Z_ARRVAL_P(variables), name, len);
}

// --- CORE ENGINE: STATE MACHINE ---
static void theme_engine_exec(smart_str *res, const char *p, const char *end, zval *vars) {
    while (p < end) {
        const char *tag = memchr(p, '{', end - p);
        if (!tag || tag + 4 >= end) {
            smart_str_appendl(res, p, end - p);
            return;
        }

        // Tulis literal sebelum tag
        smart_str_appendl(res, p, tag - p);
        p = tag;

        // FAST PATH: {{ var }}
        if (p[1] == '{') {
            const char *close = memchr(p + 2, '}', end - (p + 2));
            if (close && close[1] == '}') {
                const char *v_s = p + 2;
                const char *v_e = close;
                while (isspace(*v_s)) v_s++;
                while (v_e > v_s && isspace(*(v_e - 1))) v_e--;

                zval *v = get_val_ultra(vars, v_s, v_e - v_s);
                if (v) {
                    zval tmp; ZVAL_COPY(&tmp, v);
                    convert_to_string(&tmp);
                    // Gunakan fast-escape internal
                    zend_string *esc = php_escape_html_entities(
                        (unsigned char*)Z_STRVAL(tmp), Z_STRLEN(tmp), 0, ENT_QUOTES, NULL);
                    smart_str_append(res, esc);
                    zend_string_release(esc);
                    zval_ptr_dtor(&tmp);
                }
                p = close + 2;
                continue;
            }
        }

        // FAST PATH: {% logic %}
        if (p[1] == '%') {
            const char *c_tag = memchr(p + 2, '%', end - (p + 2));
            if (c_tag && c_tag[1] == '}') {
                const char *logic = p + 2;
                size_t logic_len = c_tag - logic;

                // FOR: " for x in y" (5 chars minimum)
                if (logic_len > 8 && memcmp(logic, " for ", 5) == 0) {
                    const char *end_f = memmem(c_tag + 2, end - (c_tag + 2), "{% endfor %}", 12);
                    if (end_f) {
                        const char *in_ptr = memmem(logic + 5, logic_len - 5, " in ", 4);
                        if (in_ptr) {
                            const char *it_s = logic + 5; size_t it_l = in_ptr - it_s;
                            const char *ls_s = in_ptr + 4; size_t ls_l = c_tag - ls_s;
                            // Quick Trim
                            while(isspace(*it_s)) { it_s++; it_l--; }
                            while(isspace(it_s[it_l-1])) it_l--;
                            while(isspace(*ls_s)) { ls_s++; ls_l--; }
                            while(isspace(ls_s[ls_l-1])) ls_l--;

                            zval *list = get_val_ultra(vars, ls_s, ls_l);
                            if (list && Z_TYPE_P(list) == IS_ARRAY) {
                                zval *entry;
                                zend_string *it_key = zend_string_init(it_s, it_l, 0);
                                ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(list), entry) {
                                    zval t; ZVAL_COPY(&t, entry);
                                    zend_hash_update(Z_ARRVAL_P(vars), it_key, &t);
                                    theme_engine_exec(res, c_tag + 2, end_f, vars);
                                } ZEND_HASH_FOREACH_END();
                                zend_hash_del(Z_ARRVAL_P(vars), it_key);
                                zend_string_release(it_key);
                            }
                        }
                        p = end_f + 12; continue;
                    }
                }
                
                // IF: " if x"
                if (logic_len > 4 && memcmp(logic, " if ", 4) == 0) {
                    const char *end_i = memmem(c_tag + 2, end - (c_tag + 2), "{% endif %}", 11);
                    if (end_i) {
                        const char *v_s = logic + 4; size_t v_l = c_tag - v_s;
                        while(isspace(*v_s)) { v_s++; v_l--; }
                        while(isspace(v_s[v_l-1])) v_l--;

                        zval *cond = get_val_ultra(vars, v_s, v_l);
                        if (cond && zend_is_true(cond)) {
                            theme_engine_exec(res, c_tag + 2, end_i, vars);
                        }
                        p = end_i + 11; continue;
                    }
                }
            }
        }
        smart_str_appendc(res, *p++);
    }
}

// --- ENTRY POINT ---
PHP_FUNCTION(theme_render) {
    zend_string *tmpl;
    zval *vars;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_STR(tmpl)
        Z_PARAM_ARRAY(vars)
    ZEND_PARSE_PARAMETERS_END();

    smart_str res = {0};
    // Hint: Alokasi awal 2x ukuran template untuk hindari resize berkali-kali
    smart_str_alloc(&res, ZSTR_LEN(tmpl) * 2, 0);

    theme_engine_exec(&res, ZSTR_VAL(tmpl), ZSTR_VAL(tmpl) + ZSTR_LEN(tmpl), vars);
    
    smart_str_0(&res);
    if (res.s) {
        RETURN_STR(res.s);
    }
    RETURN_EMPTY_STRING();
}