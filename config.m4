PHP_ARG_ENABLE(customrandom, whether to enable customrandom support,
[  --enable-customrandom   Enable customrandom support])

if test "$PHP_CUSTOMRANDOM" != "no"; then
    PHP_NEW_EXTENSION(custom_random, php_custom_random.c, $ext_shared)
fi
