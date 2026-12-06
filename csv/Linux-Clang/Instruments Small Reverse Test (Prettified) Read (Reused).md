
----
### Instruments Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 985.182 | 0.0319797 | 1490.95ms | 7932 | 2560 | 15435.6 | 7678.32 | 0.0760276 | 5.23367 | 22.791 | 4.5295 | 0.00439153 | 3.24043e-05 | 7.73174e-06 | 1(Win) | true |
| simdjson (ondemand) | 411.767 | 0.0488073 | 2559.8ms | 7932 | 1280 | 102906 | 18370.9 | 0.0877451 | 12.4138 | 60.7201 | 10.8749 | 0.0254089 | 2.76767e-05 | 5.22015e-06 | 2(Loss) | true |
