
----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8402.28 | 0.101497 | 7171.99ms | 10018896 | 80 | 1.06571e+08 | 1.13716e+06 | 0.759648 | 0.294623 | 1(Win) | true |
| Glaze | 3120.81 | 0.169828 | 9032.44ms | 9930228 | 30 | 7.96749e+08 | 3.03453e+06 | 1.62633 | 0.793248 | 2(Loss) | true |
| simdjson (reflection) | 222.739 | 0.399253 | 13005.5ms | 10018896 | 30 | 8.79961e+11 | 4.28966e+07 | 2.30315 | 11.1152 | 3(Loss) | true |
