
----
### Instruments Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1001.6 | 0.0703329 | 6154.73ms | 4197496 | 40 | 3.1606e+08 | 3.99665e+06 | 0.0305685 | 5.03729 | 26.8884 | 5.51397 | 0.000862115 | 0.0820748 | 0.00108643 | 1(Win) | true |
| simdjson (ondemand) | 772.792 | 0.0860989 | 7939.82ms | 4197496 | 30 | 5.96721e+08 | 5.17997e+06 | 0.095622 | 6.52908 | 34.3408 | 5.31858 | 0.00649224 | 0.0815076 | 0.0025214 | 2(Loss) | true |
