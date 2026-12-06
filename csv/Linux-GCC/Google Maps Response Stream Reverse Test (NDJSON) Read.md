
----
### Google Maps Response Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 847.131 | 0.0737796 | 7421.16ms | 4203059 | 80 | 9.74972e+08 | 4.73168e+06 | 0.41948 | 5.95986 | 27.2771 | 5.3627 | 0.0244979 | 0.0885707 | 0.00353978 | 1(Win) | true |
| simdjson (ondemand) | 748.528 | 0.0733546 | 8375.18ms | 4203059 | 80 | 1.23441e+09 | 5.35498e+06 | 0.034259 | 6.75654 | 26.6795 | 5.12328 | 0.0311945 | 0.0873877 | 0.00459861 | 2(Loss) | true |
