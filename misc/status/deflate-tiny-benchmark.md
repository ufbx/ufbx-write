
Current tiny Deflate benchmark results (`--compress-tiny`).
See the history of this file for effect any given optimization has on it.

```
8-15 bytes (64 arrays)
    zlib: 2980.53 ns/array, 14.50 output bytes/array
    libd: 20.51 ns/array, 19.17 output bytes/array
    ufbx: 1193.35 ns/array, 14.09 output bytes/array

16-31 bytes (64 arrays)
    zlib: 3013.00 ns/array, 19.34 output bytes/array
    libd: 22.63 ns/array, 30.41 output bytes/array
    ufbx: 1309.58 ns/array, 18.41 output bytes/array

32-63 bytes (64 arrays)
    zlib: 4780.00 ns/array, 40.83 output bytes/array
    libd: 5984.04 ns/array, 41.42 output bytes/array
    ufbx: 2629.37 ns/array, 40.36 output bytes/array

64-127 bytes (64 arrays)
    zlib: 6537.65 ns/array, 66.25 output bytes/array
    libd: 6406.23 ns/array, 66.53 output bytes/array
    ufbx: 3638.20 ns/array, 65.78 output bytes/array

128-255 bytes (64 arrays)
    zlib: 8080.41 ns/array, 64.64 output bytes/array
    libd: 7222.76 ns/array, 63.78 output bytes/array
    ufbx: 4266.96 ns/array, 64.22 output bytes/array

256-511 bytes (64 arrays)
    zlib: 13736.45 ns/array, 117.28 output bytes/array
    libd: 8184.34 ns/array, 115.33 output bytes/array
    ufbx: 7596.32 ns/array, 116.25 output bytes/array

512-1024 bytes (64 arrays)
    zlib: 30726.48 ns/array, 246.61 output bytes/array
    libd: 12526.99 ns/array, 245.66 output bytes/array
    ufbx: 13393.15 ns/array, 247.28 output bytes/array
```
