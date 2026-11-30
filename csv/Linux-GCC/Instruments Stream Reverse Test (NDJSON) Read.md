
----
### Instruments Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1013.75 | 0.087525 | 6085.1ms | 4197496 | 30 | 3.58345e+08 | 3.94874e+06 | 0.164076 | 4.9825 | 26.573 | 5.34548 | 0.0008341 | 0.0819565 | 0.00173426 | 1(Win) | true |
| simdjson (ondemand) | 834.193 | 0.0839986 | 7378.23ms | 4197496 | 80 | 1.29981e+09 | 4.7987e+06 | 0.102442 | 6.05136 | 30.2001 | 5.30821 | 0.0105718 | 0.0813073 | 0.00144019 | 2(Loss) | true |
