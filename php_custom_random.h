#ifndef PHP_CUSTOM_RANDOM_H
#define PHP_CUSTOM_RANDOM_H

#define PHP_CUSTOM_RANDOM_EXTNAME "custom_random"
#define PHP_CUSTOM_RANDOM_VERSION "1.0"

ZEND_BEGIN_ARG_INFO_EX(arginfo_custom_random_bytes, 0, 0, 1)
    ZEND_ARG_INFO(0, length)
ZEND_END_ARG_INFO()

PHP_FUNCTION(custom_random_bytes);

extern zend_module_entry custom_random_module_entry;
#define phpext_custom_random_ptr &custom_random_module_entry

#endif /* PHP_CUSTOM_RANDOM_H */
