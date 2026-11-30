
----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16208.5 | 0.230746 | 4972.46ms | 716365 | 1280 | 1.21078e+07 | 42149.5 | 0.00168112 | 0.306912 | 1.0728 | 0.170355 | 0.000210796 | 0.00349673 | 8.47159e-06 | 1(Win) | true |
| Glaze | 5369.69 | 0.19383 | 6919.66ms | 716365 | 1280 | 7.78437e+07 | 127229 | 0.33222 | 0.936324 | 2.80754 | 0.461218 | 0.000598923 | 0.00504337 | 3.21578e-05 | 2(Loss) | true |
