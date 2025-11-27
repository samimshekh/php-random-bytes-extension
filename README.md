# custom_random_bytes — PHP Extension

Ye ek custom PHP extension hai jo high-performance C language ke through
cryptographically secure random bytes generate karta hai.

## Build Steps

```bash
./build.sh

# ya

phpize
./configure
make
````

## Test

```bash
php -d extension=./modules/custom_random.so -f test.php
```

## Function

```
string custom_random_bytes(int length)
```

`length` ke hisab se random bytes (hex format me) return karta hai.