
----
### Stream Formats Small Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Small%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4004.89 | 0.0652321 | 5724.75ms | 16002592 | 80 | 4.94324e+08 | 3.81065e+06 | 0.130902 | 1.25873 | 7.26215 | 1.1795 | 0.00076188 | 0.0334317 | 0.00346635 | 1(Win) | true |
| simdjson (ondemand) | 3190.75 | 0.101236 | 7167.09ms | 16002592 | 30 | 7.03374e+08 | 4.78298e+06 | 0.0517708 | 1.57991 | 7.89338 | 1.13993 | 0.000704434 | 0.0380198 | 0.00396902 | 2(Loss) | true |
