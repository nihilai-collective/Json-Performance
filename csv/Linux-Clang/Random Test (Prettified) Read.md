
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1899.03 | 0.0257158 | 8885.26ms | 676745 | 1280 | 9.77675e+06 | 339854 | 0.230304 | 2.65678 | 11.8406 | 2.18826 | 0.00718537 | 0.0296024 | 9.48936e-06 | 1(Win) | true |
| simdjson (ondemand) | 1548.78 | 0.0831367 | 5404.15ms | 676745 | 160 | 1.92034e+07 | 416713 | 0.153017 | 3.25938 | 13.2711 | 2.30372 | 0.0120083 | 0.0393295 | 2.04933e-05 | 2(Loss) | true |
