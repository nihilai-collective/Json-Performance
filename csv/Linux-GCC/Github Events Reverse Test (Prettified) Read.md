
----
### Github Events Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1109.85 | 0.0206247 | 6351.12ms | 65103 | 4890 | 650970 | 55942 | 0.0260362 | 4.58322 | 16.5789 | 3.26427 | 0.0137295 | 3.76374e-05 | 2.20447e-05 | 1(Win) | true |
| simdjson (ondemand) | 599.091 | 0.0394076 | 5658.02ms | 65103 | 2560 | 4.26988e+06 | 103635 | 0.0984392 | 8.46606 | 30.1813 | 6.05901 | 0.0508474 | 0.000166761 | 0.000116018 | 2(Loss) | true |
