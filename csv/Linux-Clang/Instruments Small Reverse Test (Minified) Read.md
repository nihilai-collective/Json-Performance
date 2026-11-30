
----
### Instruments Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 597.452 | 0.131601 | 1481.95ms | 4669 | 160 | 15391.6 | 7452.83 | 0.144533 | 8.6619 | 37.2712 | 7.42258 | 0.0104586 | 5.88991e-05 | 2.27565e-05 | 1(Win) | true |
| simdjson (ondemand) | 244.961 | 0.0362645 | 2543.58ms | 4669 | 2560 | 111239 | 18177.2 | 0.150308 | 20.7557 | 104.539 | 18.8931 | 0.0350369 | 6.40026e-05 | 1.74857e-05 | 2(Loss) | true |
