
----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11845.5 | 0.375351 | 771.857ms | 4669 | 40 | 79.6308 | 375.9 | 0.053234 | 0.472671 | 1.568 | 0.2281 | 0.000214179 | 8.56714e-05 | 4.28357e-05 | 1(Win) | true |
| Glaze | 2438.36 | 0.303047 | 923.723ms | 4669 | 1280 | 39199.6 | 1826.11 | 0.144685 | 2.10372 | 3.68387 | 0.507818 | 0.000293659 | 5.94011e-05 | 9.53764e-06 | 2(Loss) | true |
