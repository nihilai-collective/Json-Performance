
----
### Github Events Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1184.85 | 0.0482718 | 904.491ms | 2158 | 4890 | 3437.71 | 1736.95 | 0.146674 | 4.43047 | 16.0385 | 3.09917 | 0.0027795 | 7.23043e-05 | 1.22245e-05 | 1(Win) | true |
| simdjson (ondemand) | 978.824 | 0.0713124 | 934.502ms | 2158 | 1280 | 2877.62 | 2102.55 | 0.0484393 | 5.33446 | 20.772 | 3.96478 | 0.00178153 | 4.77873e-05 | 2.17215e-06 | 2(Loss) | true |
