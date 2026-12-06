
----
### Instruments Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1797.45 | 0.0686662 | 7193.87ms | 4197496 | 160 | 3.74174e+08 | 2.22707e+06 | 0.0701843 | 2.80847 | 14.3256 | 2.72654 | 0.000486078 | 0.0806564 | 0.000314567 | 1(Win) | true |
| simdjson (ondemand) | 1582.79 | 0.0800332 | 8155.5ms | 4197496 | 40 | 1.63883e+08 | 2.52911e+06 | 0.0065103 | 3.19471 | 16.4635 | 2.65412 | 0.00365248 | 0.0798917 | 0.000363645 | 2(Loss) | true |
