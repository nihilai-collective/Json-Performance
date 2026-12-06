
----
### Twitter Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1003.53 | 0.0683366 | 1088.1ms | 3808 | 1280 | 7828.06 | 3618.83 | 0.0162535 | 5.19241 | 21.2537 | 3.99606 | 0.0020754 | 5.64191e-05 | 3.34411e-05 | 1(Win) | true |
| simdjson (ondemand) | 545.368 | 0.0348944 | 1391.97ms | 3808 | 4890 | 26402 | 6658.98 | 0.0242518 | 9.46196 | 42.0675 | 8.39391 | 0.0100597 | 5.91264e-05 | 1.60033e-05 | 2(Loss) | true |
