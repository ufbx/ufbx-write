
Current tiny Deflate benchmark results (`--compress-tiny`).
See the history of this file for effect any given optimization has on it.

```
8-15 bytes (64 arrays)
    zlib: 2903.00 ns/array, 14.50 output bytes/array
    libd: 20.76 ns/array, 19.17 output bytes/array
    ufbx: 13503.85 ns/array, 14.09 output bytes/array

16-31 bytes (64 arrays)
    zlib: 2945.01 ns/array, 19.34 output bytes/array
    libd: 23.65 ns/array, 30.41 output bytes/array
    ufbx: 13352.37 ns/array, 18.41 output bytes/array

32-63 bytes (64 arrays)
    zlib: 4662.13 ns/array, 40.83 output bytes/array
    libd: 6006.27 ns/array, 41.42 output bytes/array
    ufbx: 15159.82 ns/array, 40.36 output bytes/array

64-127 bytes (64 arrays)
    zlib: 6456.76 ns/array, 66.25 output bytes/array
    libd: 6402.69 ns/array, 66.53 output bytes/array
    ufbx: 15994.30 ns/array, 65.78 output bytes/array

128-255 bytes (64 arrays)
    zlib: 8014.36 ns/array, 64.64 output bytes/array
    libd: 7196.95 ns/array, 63.78 output bytes/array
    ufbx: 16827.66 ns/array, 64.22 output bytes/array

256-511 bytes (64 arrays)
    zlib: 13814.77 ns/array, 117.28 output bytes/array
    libd: 8165.32 ns/array, 115.33 output bytes/array
    ufbx: 19461.24 ns/array, 116.25 output bytes/array

512-1024 bytes (64 arrays)
    zlib: 30668.27 ns/array, 246.61 output bytes/array
    libd: 12533.83 ns/array, 245.66 output bytes/array
    ufbx: 24187.95 ns/array, 247.28 output bytes/array
```
