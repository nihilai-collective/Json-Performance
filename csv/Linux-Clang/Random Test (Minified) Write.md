
----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13289.2 | 0.0636536 | 4100.17ms | 461466 | 2560 | 1.13754e+06 | 33116.1 | 0.152476 | 0.378333 | 1.61175 | 0.233655 | 0.000574757 | 0.0091896 | 9.6635e-06 | 1(Win) | true |
| Glaze | 3540 | 0.161319 | 6760.63ms | 461466 | 2560 | 1.02963e+08 | 124319 | 0.0381764 | 1.40447 | 5.36878 | 0.791465 | 0.00992035 | 0.0425328 | 6.77841e-05 | 2(Loss) | true |
