
----
### Stream Formats Small Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Small%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Stream%20Formats%20Small%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3892.84 | 0.113375 | 5896.9ms | 16002592 | 30 | 5.92652e+08 | 3.92034e+06 | 0.0174155 | 1.29956 | 7.3493 | 1.19402 | 0.000802864 | 0.032761 | 0.00368863 | 1(Win) | true |
| simdjson (ondemand) | 3523.54 | 0.10385 | 6487.18ms | 16002592 | 30 | 6.0696e+08 | 4.33123e+06 | 0.0969416 | 1.43334 | 7.89441 | 1.14016 | 0.000733198 | 0.0362634 | 0.00254519 | 2(Loss) | true |
