
----
### Random Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1241.5 | 0.205974 | 1352.67ms | 8150 | 320 | 53210.2 | 6260.5 | 0.0113297 | 4.16134 | 17.2903 | 3.47387 | 0.00595936 | 0.000124233 | 9.5092e-05 | 1(Win) | true |
| simdjson (ondemand) | 779.463 | 0.0523326 | 1718.58ms | 8150 | 1280 | 34856.1 | 9971.54 | 0.13018 | 6.53788 | 30.0174 | 5.39632 | 0.0114018 | 6.3171e-05 | 3.42216e-05 | 2(Loss) | true |
