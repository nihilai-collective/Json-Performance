
----
### Random Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1302.43 | 0.028942 | 1322.58ms | 8150 | 4890 | 14587.2 | 5967.64 | 0.131104 | 3.95257 | 16.98 | 3.33657 | 0.00600974 | 8.83235e-05 | 4.97823e-05 | 1(Win) | true |
| simdjson (ondemand) | 771.104 | 0.0483305 | 1734.99ms | 8150 | 1280 | 30376.9 | 10079.6 | 0.031009 | 6.63481 | 27.7585 | 5.45129 | 0.0151623 | 0.000129505 | 7.02646e-05 | 2(Loss) | true |
