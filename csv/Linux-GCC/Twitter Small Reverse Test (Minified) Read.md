
----
### Twitter Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 790.584 | 0.0443397 | 1067.37ms | 2889 | 2560 | 6112.59 | 3484.98 | 0.00812574 | 6.56691 | 27.1748 | 5.11803 | 0.00436867 | 4.62422e-05 | 1.18986e-05 | 1(Win) | true |
| simdjson (ondemand) | 411.231 | 0.176774 | 1391.48ms | 2889 | 160 | 22443.1 | 6699.81 | 0.00830179 | 12.5883 | 56.2323 | 11.3378 | 0.0112063 | 4.11042e-05 | 2.16338e-06 | 2(Loss) | true |
