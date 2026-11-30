
----
### Apache Builds Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1591.92 | 0.0486031 | 9722.53ms | 4212000 | 160 | 2.40649e+08 | 2.5233e+06 | 0.00111586 | 3.17185 | 14.8797 | 2.81406 | 0.0144474 | 0.0670046 | 0.00243734 | 1(Win) | true |
| simdjson (ondemand) | 1348.97 | 0.0930848 | 5390.99ms | 4212000 | 30 | 2.30489e+08 | 2.97773e+06 | 0.0752434 | 3.74112 | 15.6651 | 2.91259 | 0.0114402 | 0.0666114 | 0.00376398 | 2(Loss) | true |
