
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2157.05 | 0.0459413 | 4455.5ms | 83958 | 2560 | 744476 | 37119.5 | 0.0473327 | 2.34003 | 10.2229 | 1.91942 | 0.00387481 | 2.50451e-05 | 1.4479e-05 | 1(Win) | true |
| simdjson (ondemand) | 1811.7 | 0.130808 | 5162.52ms | 83958 | 160 | 534739 | 44195.3 | 0.0177369 | 2.7905 | 11.0298 | 1.89688 | 0.00915294 | 3.34989e-05 | 1.92805e-05 | 2(Loss) | true |
