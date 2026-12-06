
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3554.68 | 0.416443 | 8933.35ms | 1151920 | 160 | 2.65018e+08 | 309045 | 0.124927 | 1(Win) | true |
| Jsonifier (two-stage) | 3415.4 | 0.15441 | 9413.01ms | 1151920 | 80 | 1.97335e+07 | 321648 | 0.138097 | 2(Loss) | true |
| simdjson (reflection) | 2468.76 | 0.0602138 | 6214.84ms | 1151920 | 640 | 4.59473e+07 | 444984 | 0.0416022 | 3(Loss) | true |
| simdjson (ondemand) | 2455.24 | 0.0868295 | 6254.03ms | 1151920 | 160 | 2.41497e+07 | 447434 | 0.055816 | 4(Loss) | true |
| Glaze | 1919.67 | 0.355261 | 7996.48ms | 1151920 | 640 | 2.64524e+09 | 572262 | 1.81807 | 5(Loss) | true |
