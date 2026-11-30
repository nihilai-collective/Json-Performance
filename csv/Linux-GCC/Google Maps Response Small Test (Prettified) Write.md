
----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 23198.5 | 0.346569 | 761.445ms | 11521 | 4890 | 13174.9 | 473.619 | 0.302175 | 0.240403 | 0.824842 | 0.097995 | 8.7011e-05 | 2.13889e-05 | 1.49811e-05 | 1(Win) | true |
| Glaze | 5914.4 | 0.181481 | 905.374ms | 11521 | 640 | 7274.49 | 1857.72 | 0.0571612 | 0.885216 | 3.91051 | 0.66522 | 0.000238152 | 1.69527e-05 | 9.49353e-07 | 2(Loss) | true |
| simdjson (reflection) | 519.568 | 0.109666 | 2857.12ms | 11521 | 4890 | 2.62997e+06 | 21146.9 | 0.267733 | 9.74708 | 38.0506 | 7.00816 | 0.012403 | 0.000136108 | 7.9272e-05 | 3(Loss) | true |
