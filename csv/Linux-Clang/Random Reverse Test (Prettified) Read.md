
----
### Random Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1245.63 | 0.0258131 | 6686.19ms | 676745 | 640 | 1.14481e+07 | 518126 | 0.00352756 | 4.05326 | 18.2071 | 3.67853 | 0.00926908 | 0.0253593 | 1.92535e-05 | 1(Win) | true |
| simdjson (ondemand) | 750.024 | 0.121697 | 5468.67ms | 676745 | 40 | 4.38654e+07 | 860498 | 0.0206282 | 6.73348 | 30.9161 | 5.60571 | 0.0206647 | 0.0402324 | 3.20653e-05 | 2(Loss) | true |
