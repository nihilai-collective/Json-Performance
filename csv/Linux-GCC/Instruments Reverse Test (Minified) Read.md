
----
### Instruments Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 661.158 | 0.0351462 | 8362.67ms | 108313 | 640 | 1.92969e+06 | 156234 | 0.00703523 | 7.64052 | 36.4834 | 7.22575 | 0.0102186 | 6.16991e-05 | 5.1226e-05 | 1(Win) | true |
| simdjson (ondemand) | 246.161 | 0.0301152 | 5431.82ms | 108313 | 640 | 1.02206e+07 | 419626 | 0.100468 | 20.536 | 90.517 | 18.398 | 0.0875826 | 9.52535e-05 | 6.28387e-05 | 2(Loss) | true |
