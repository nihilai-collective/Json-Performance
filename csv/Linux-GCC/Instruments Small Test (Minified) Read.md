
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1604.82 | 0.0550431 | 1001.26ms | 4669 | 2560 | 5970.92 | 2774.59 | 0.248867 | 3.22563 | 12.9093 | 2.61086 | 0.00188486 | 3.57243e-05 | 4.43417e-06 | 1(Win) | true |
| simdjson (ondemand) | 1471.86 | 0.0365677 | 1025.39ms | 4669 | 4890 | 5984.41 | 3025.23 | 0.100667 | 3.51465 | 15.0696 | 2.44142 | 0.000980053 | 4.19159e-05 | 7.48968e-06 | 2(Loss) | true |
