
----
### Instruments Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 659.754 | 0.0424632 | 8450.83ms | 108313 | 640 | 2.8288e+06 | 156566 | 0.00313874 | 7.67097 | 36.0036 | 7.18822 | 0.0114156 | 2.26773e-05 | 1.53058e-05 | 1(Win) | true |
| simdjson (ondemand) | 247.68 | 0.0672246 | 5420.4ms | 108313 | 320 | 2.51527e+07 | 417051 | 0.0133575 | 20.4159 | 99.1703 | 17.8988 | 0.0728683 | 5.27407e-05 | 3.74205e-05 | 2(Loss) | true |
