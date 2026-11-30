
----
### Random Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1492.69 | 0.0376868 | 6174.4ms | 676745 | 640 | 1.6993e+07 | 432371 | 0.00936319 | 3.38174 | 16.1208 | 3.14321 | 0.00783542 | 0.0128345 | 2.96456e-05 | 1(Win) | true |
| simdjson (ondemand) | 810.769 | 0.0773132 | 5360.61ms | 676745 | 30 | 1.13628e+07 | 796027 | 0.0509664 | 6.23517 | 26.9387 | 5.27425 | 0.0194959 | 0.0247645 | 2.2559e-05 | 2(Loss) | true |
