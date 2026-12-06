
----
### Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Amazon%20Cellphones%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4749.57 | 0.176354 | 6323.15ms | 277673 | 160 | 1.54686e+06 | 55754.5 | 0.0316018 | 1.07169 | 4.33535 | 0.708892 | 0.0054112 | 1.01288e-06 | 1.80068e-07 | 1(Win) | true |
| simdjson (ondemand) | 3987.25 | 0.0230388 | 7377.91ms | 277673 | 4890 | 1.14485e+06 | 66414.1 | 0.0668722 | 1.27517 | 4.65674 | 0.757934 | 0.00314292 | 5.32397e-06 | 3.00997e-06 | 2(Loss) | true |
