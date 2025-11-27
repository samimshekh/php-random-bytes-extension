#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php.h"
#include "php_custom_random.h"

#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>

#ifdef __linux__
#include <sys/syscall.h>
#include <linux/random.h>
#include <sys/random.h>
#endif

/* Function entries */
static zend_function_entry custom_random_functions[] = {
    PHP_FE(custom_random_bytes, arginfo_custom_random_bytes)
    PHP_FE_END
};

zend_module_entry custom_random_module_entry = {
    STANDARD_MODULE_HEADER,
    PHP_CUSTOM_RANDOM_EXTNAME,
    custom_random_functions,
    NULL, /* MINIT */
    NULL, /* MSHUTDOWN */
    NULL, /* RINIT */
    NULL, /* RSHUTDOWN */
    NULL, /* MINFO */
    PHP_CUSTOM_RANDOM_VERSION,
    STANDARD_MODULE_PROPERTIES
};

ZEND_GET_MODULE(custom_random)

/* Helper: fill buffer with secure random bytes
   Try getrandom() (if available), fallback to /dev/urandom.
   Returns 0 on success, -1 on failure with errno set.
*/
static int fill_secure_random(unsigned char *buf, size_t len) {
#ifdef SYS_getrandom
    size_t offset = 0;
    while (offset < len) {
        ssize_t r = syscall(SYS_getrandom, buf + offset, len - offset, 0);
        if (r < 0) {
            if (errno == EINTR) continue;
            /* If getrandom is not supported, break to fallback. */
            if (errno == ENOSYS || errno == EPERM) break;
            return -1;
        }
        offset += (size_t)r;
    }
    if (offset == len) return 0;
    /* else fall through to /dev/urandom */
#endif

    int fd = open("/dev/urandom", O_RDONLY);
    if (fd < 0) return -1;

    size_t read_total = 0;
    while (read_total < len) {
        ssize_t r = read(fd, buf + read_total, len - read_total);
        if (r < 0) {
            if (errno == EINTR) continue;
            close(fd);
            return -1;
        }
        if (r == 0) break; /* unexpected EOF */
        read_total += (size_t)r;
    }
    close(fd);
    if (read_total == len) return 0;
    return -1;
}

/* PHP function: custom_random_bytes(int $length): string|false */
PHP_FUNCTION(custom_random_bytes)
{
    zend_long length;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "l", &length) == FAILURE) {
        RETURN_FALSE;
    }

    if (length <= 0) {
        php_error_docref(NULL, E_WARNING, "Length must be positive");
        RETURN_FALSE;
    }

    /* limit length to something reasonable to avoid huge allocations */
    if (length > 10 * 1024 * 1024) { /* 10 MB limit */
        php_error_docref(NULL, E_WARNING, "Requested length too large");
        RETURN_FALSE;
    }

    unsigned char *buf = emalloc((size_t)length);
    if (!buf) {
        php_error_docref(NULL, E_WARNING, "Memory allocation failure");
        RETURN_FALSE;
    }

    if (fill_secure_random(buf, (size_t)length) != 0) {
        efree(buf);
        php_error_docref(NULL, E_WARNING, "Unable to acquire secure random bytes: %s", strerror(errno));
        RETURN_FALSE;
    }

    RETVAL_STRINGL((char*)buf, (size_t)length);
    efree(buf);
}
