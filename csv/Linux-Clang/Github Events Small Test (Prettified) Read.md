
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2457.72 | 0.43548 | 820.819ms | 2158 | 2560 | 34042 | 837.374 | 0.417668 | 2.14415 | 6.96664 | 1.35264 | 0.00047552 | 0.000147163 | 4.29e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2116.08 | 0.373035 | 838.572ms | 2158 | 30 | 394.875 | 972.567 | 0.116395 | 2.44671 | 8.82298 | 1.42308 | 0.000494285 | 3.08928e-05 | 0 | 2(Loss) | true |
| Glaze | 2005.6 | 0.451832 | 839.587ms | 2158 | 1280 | 27515.7 | 1026.14 | 0.27767 | 2.61986 | 9.71131 | 1.86145 | 0.000485838 | 8.76101e-05 | 1.84633e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1651.86 | 0.208374 | 864.829ms | 2158 | 4890 | 32957.2 | 1245.88 | 0.489021 | 3.14287 | 10.0417 | 1.63438 | 0.00107509 | 0.000102249 | 2.24589e-05 | 4(Loss) | true |
