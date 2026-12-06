
Current tiny Deflate benchmark results (`--compress-tiny`).
See the history of this file for effect any given optimization has on it.

```
8-15 bytes (64 arrays)
    zlib: 2961.00 ns/array, 14.50 output bytes/array
    libd: 22.58 ns/array, 19.17 output bytes/array
    ufbx: 17003.71 ns/array, 13.98 output bytes/array

16-31 bytes (64 arrays)
    zlib: 3050.48 ns/array, 19.34 output bytes/array
    libd: 22.71 ns/array, 30.41 output bytes/array
    ufbx: 16852.37 ns/array, 18.41 output bytes/array

32-63 bytes (64 arrays)
    zlib: 4803.19 ns/array, 40.83 output bytes/array
    libd: 6121.91 ns/array, 41.42 output bytes/array
    ufbx: 18765.31 ns/array, 40.30 output bytes/array

64-127 bytes (64 arrays)
    zlib: 6734.12 ns/array, 66.25 output bytes/array
    libd: 6518.77 ns/array, 66.53 output bytes/array
    ufbx: 19398.47 ns/array, 65.58 output bytes/array

128-255 bytes (64 arrays)
    zlib: 8308.92 ns/array, 64.64 output bytes/array
    libd: 7317.12 ns/array, 63.78 output bytes/array
    ufbx: 20299.47 ns/array, 64.20 output bytes/array

256-511 bytes (64 arrays)
    zlib: 14098.68 ns/array, 117.28 output bytes/array
    libd: 8279.52 ns/array, 115.33 output bytes/array
    ufbx: 21652.66 ns/array, 116.25 output bytes/array

512-1024 bytes (64 arrays)
    zlib: 31353.10 ns/array, 246.61 output bytes/array
    libd: 12620.77 ns/array, 245.66 output bytes/array
    ufbx: 26561.35 ns/array, 247.28 output bytes/array
```
