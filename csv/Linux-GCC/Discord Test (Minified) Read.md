
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1643.66 | 0.0342728 | 4011.17ms | 56369 | 4890 | 614417 | 32706 | 0.10656 | 3.07052 | 13.3792 | 2.65031 | 0.00440759 | 4.1452e-05 | 2.51411e-05 | 1(Win) | true |
| simdjson (ondemand) | 1298.88 | 0.114495 | 4876.54ms | 56369 | 320 | 718559 | 41387.7 | 0.0518906 | 3.89421 | 15.7324 | 2.79578 | 0.00977604 | 3.74763e-05 | 2.30623e-05 | 2(Loss) | true |
