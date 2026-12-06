
Current tiny Deflate benchmark results (`--compress-tiny`).
See the history of this file for effect any given optimization has on it.

```
8-15 bytes (64 arrays)
    zlib: 3018.33 ns/array, 14.50 output bytes/array
    libd: 21.01 ns/array, 19.17 output bytes/array
    ufbx: 16654.26 ns/array, 13.98 output bytes/array

16-31 bytes (64 arrays)
    zlib: 3062.82 ns/array, 19.34 output bytes/array
    libd: 22.91 ns/array, 30.41 output bytes/array
    ufbx: 16676.49 ns/array, 18.41 output bytes/array

32-63 bytes (64 arrays)
    zlib: 4865.49 ns/array, 40.83 output bytes/array
    libd: 6238.31 ns/array, 41.42 output bytes/array
    ufbx: 18577.15 ns/array, 40.30 output bytes/array

64-127 bytes (64 arrays)
    zlib: 6759.51 ns/array, 66.25 output bytes/array
    libd: 6659.06 ns/array, 66.53 output bytes/array
    ufbx: 19246.97 ns/array, 65.58 output bytes/array

128-255 bytes (64 arrays)
    zlib: 8311.44 ns/array, 64.64 output bytes/array
    libd: 7481.39 ns/array, 63.78 output bytes/array
    ufbx: 20208.32 ns/array, 64.20 output bytes/array

256-511 bytes (64 arrays)
    zlib: 14308.29 ns/array, 117.28 output bytes/array
    libd: 8529.93 ns/array, 115.33 output bytes/array
    ufbx: 21571.80 ns/array, 116.25 output bytes/array

512-1024 bytes (64 arrays)
    zlib: 31655.88 ns/array, 246.61 output bytes/array
    libd: 12906.81 ns/array, 245.66 output bytes/array
    ufbx: 26341.02 ns/array, 247.28 output bytes/array
```
