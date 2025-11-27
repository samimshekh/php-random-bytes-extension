<?php
if (!function_exists('custom_random_bytes')) {
    fwrite(STDERR, "custom_random_bytes() not available. Did you load the extension?\n");
    exit(1);
}

$len = 16;
$bytes = custom_random_bytes($len);
if ($bytes === false) {
    fwrite(STDERR, "custom_random_bytes() failed\n");
    exit(1);
}

echo "Random (hex, {$len} bytes): " . bin2hex($bytes) . PHP_EOL;
