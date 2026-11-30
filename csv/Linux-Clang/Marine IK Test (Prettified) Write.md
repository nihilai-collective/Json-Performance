
----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5822.7 | 0.136391 | 5233.61ms | 10018896 | 40 | 2.00364e+08 | 1.64095e+06 | 0.220316 | 0.425103 | 1(Win) | true |
| Glaze | 2566.46 | 0.199956 | 5609.27ms | 9930228 | 30 | 1.63321e+09 | 3.68999e+06 | 0.220365 | 0.964548 | 2(Loss) | true |
