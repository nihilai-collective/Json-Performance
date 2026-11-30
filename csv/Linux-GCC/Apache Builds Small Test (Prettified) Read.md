
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2304.24 | 0.0853557 | 879.378ms | 3370 | 1280 | 1814.18 | 1394.77 | 0.0717569 | 2.2594 | 8.45282 | 1.51276 | 0.000650733 | 5.37834e-05 | 6.4911e-06 | 1(Win) | true |
| simdjson (ondemand) | 1928.89 | 0.0899521 | 901.122ms | 3370 | 2560 | 5750.55 | 1666.19 | 0.485971 | 2.69107 | 9.48101 | 1.70505 | 0.00237308 | 0.000102003 | 3.62806e-05 | 2(Loss) | true |
