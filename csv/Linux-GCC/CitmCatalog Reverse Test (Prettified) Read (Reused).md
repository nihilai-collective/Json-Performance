
----
### CitmCatalog Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1610.43 | 0.0569599 | 9202.35ms | 1151920 | 640 | 9.66225e+07 | 682150 | 0.127456 | 3.14031 | 15.4303 | 3.08376 | 0.00783341 | 0.0338214 | 4.07811e-05 | 1(Win) | true |
| simdjson (ondemand) | 956.296 | 0.051705 | 7522.5ms | 1151920 | 320 | 1.12895e+08 | 1.14876e+06 | 0.374448 | 5.28905 | 27.8135 | 5.60078 | 0.0130573 | 0.0650457 | 5.70162e-05 | 2(Loss) | true |
