
----
### Instruments Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1026.85 | 0.114594 | 6019.64ms | 4197496 | 30 | 5.98701e+08 | 3.89837e+06 | 0.0524876 | 4.9369 | 26.6986 | 5.34638 | 0.000801891 | 0.0809239 | 0.00115463 | 1(Win) | true |
| simdjson (ondemand) | 863.689 | 0.0558498 | 7138.4ms | 4197496 | 40 | 2.68021e+08 | 4.63482e+06 | 0.0618664 | 5.85539 | 30.1946 | 5.308 | 0.00614189 | 0.0802621 | 0.00172383 | 2(Loss) | true |
