
----
### Random Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1196.86 | 0.0644861 | 7479.88ms | 728486 | 160 | 2.24186e+07 | 580468 | 0.0199459 | 4.23119 | 19.3163 | 3.86158 | 0.00726073 | 0.0392249 | 2.10797e-05 | 1(Win) | true |
| simdjson (ondemand) | 775.459 | 0.0984212 | 5700.58ms | 728486 | 320 | 2.48801e+08 | 895906 | 0.134893 | 6.48763 | 30.7655 | 5.53874 | 0.0131274 | 0.0580082 | 2.94961e-05 | 2(Loss) | true |
