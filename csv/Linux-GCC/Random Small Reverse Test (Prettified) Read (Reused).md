
----
### Random Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1480.19 | 0.0480134 | 1296.98ms | 8150 | 1280 | 8136.1 | 5250.99 | 0.0262977 | 3.46968 | 15.4101 | 2.98969 | 0.00620485 | 2.05138e-05 | 3.06748e-06 | 1(Win) | true |
| simdjson (ondemand) | 828.667 | 0.0413349 | 1700.05ms | 8150 | 1280 | 19239.8 | 9379.46 | 0.0361697 | 6.14669 | 26.1926 | 5.10638 | 0.0143264 | 2.38689e-05 | 6.90184e-06 | 2(Loss) | true |
