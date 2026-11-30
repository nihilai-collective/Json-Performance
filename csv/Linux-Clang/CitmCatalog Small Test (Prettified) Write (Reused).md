
----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10036.4 | 0.28625 | 805.364ms | 6938 | 2560 | 9116.75 | 659.257 | 0.450589 | 0.532686 | 1.81162 | 0.263332 | 0.000145541 | 1.66092e-05 | 2.92772e-06 | 1(Win) | true |
| Glaze | 3481.71 | 0.171637 | 933.574ms | 6960 | 4890 | 52355.6 | 1906.41 | 0.389256 | 1.48022 | 3.8717 | 0.645259 | 0.000295348 | 3.58755e-05 | 1.43678e-05 | 2(Loss) | true |
