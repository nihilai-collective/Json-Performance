
----
### Stream Formats Small Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Small%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3735.54 | 0.0794217 | 6144.97ms | 16002592 | 80 | 8.42253e+08 | 4.08542e+06 | 0.0631711 | 1.3514 | 7.61693 | 1.22417 | 0.00078617 | 0.0331886 | 0.00246606 | 1(Win) | true |
| simdjson (ondemand) | 3209.63 | 0.0731696 | 7192.65ms | 16002592 | 30 | 3.63122e+08 | 4.75483e+06 | 0.106167 | 1.57337 | 8.54551 | 1.23911 | 0.00172598 | 0.036409 | 0.0025295 | 2(Loss) | true |
