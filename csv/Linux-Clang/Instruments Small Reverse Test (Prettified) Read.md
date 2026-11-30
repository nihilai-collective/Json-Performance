
----
### Instruments Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 934.485 | 0.0415509 | 1532.3ms | 7932 | 2560 | 28961.5 | 8094.88 | 0.0427584 | 5.51545 | 24.1984 | 4.66667 | 0.00524103 | 2.66917e-05 | 5.36789e-06 | 1(Win) | true |
| simdjson (ondemand) | 415.816 | 0.0265269 | 2536.74ms | 7932 | 4890 | 113879 | 18192.1 | 0.102974 | 12.2859 | 61.1897 | 10.9786 | 0.0237438 | 4.48341e-05 | 1.48244e-05 | 2(Loss) | true |
