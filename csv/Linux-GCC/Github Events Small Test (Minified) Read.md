
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1373.82 | 0.115127 | 834.095ms | 1691 | 40 | 73.0538 | 1173.85 | 0.0809958 | 3.87605 | 13.5429 | 2.48019 | 0.00119752 | 2.95683e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 1218.33 | 0.0735397 | 852.838ms | 1691 | 2560 | 2425.71 | 1323.66 | 0.300196 | 4.35099 | 15.1632 | 2.87463 | 0.000598527 | 8.73189e-05 | 2.31002e-05 | 2(Loss) | true |
