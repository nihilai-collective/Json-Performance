
----
### Random Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 894.851 | 0.0998874 | 7976.4ms | 4506447 | 30 | 6.90414e+08 | 4.80268e+06 | 0.0755514 | 5.64848 | 26.3181 | 5.18201 | 0.0158103 | 0.0804245 | 0.00794981 | 1(Win) | true |
| simdjson (ondemand) | 512.63 | 0.109196 | 6239.2ms | 4506447 | 30 | 2.51417e+09 | 8.38359e+06 | 0.2157 | 9.90165 | 40.1324 | 7.92801 | 0.0367964 | 0.0792588 | 0.0169264 | 2(Loss) | true |
