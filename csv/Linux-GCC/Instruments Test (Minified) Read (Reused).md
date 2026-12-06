
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1738.73 | 0.0222726 | 6849.38ms | 108313 | 4890 | 856145 | 59408.4 | 0.0356206 | 2.92797 | 12.4917 | 2.48028 | 0.00323092 | 8.97573e-06 | 4.48031e-06 | 1(Win) | true |
| simdjson (ondemand) | 1601.92 | 0.137065 | 7332.92ms | 108313 | 320 | 2.49967e+06 | 64482.3 | 0.043073 | 3.16854 | 14.4536 | 2.29444 | 0.00633655 | 5.21348e-05 | 3.84014e-05 | 2(Loss) | true |
