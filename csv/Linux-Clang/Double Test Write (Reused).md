
----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 952.622 | 0.136003 | 934.396ms | 1997 | 2560 | 18925.7 | 1999.21 | 0.0189955 | 5.41249 | 17.6179 | 1.04106 | 0.000600706 | 0.000108952 | 1.21276e-05 | 1(Win) | true |
| Glaze | 702.326 | 0.0940611 | 986.637ms | 1798 | 4890 | 25788.8 | 2441.47 | 0.19741 | 7.34495 | 26.4321 | 2.17242 | 0.000888854 | 0.000235435 | 8.81461e-05 | 2(Loss) | true |
