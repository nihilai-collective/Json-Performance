
----
### Random Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 836.889 | 0.202614 | 6824.74ms | 461466 | 30 | 3.40569e+07 | 525862 | 0.075071 | 6.11309 | 29.0172 | 5.82605 | 0.00954913 | 0.0354297 | 2.35481e-05 | 1(Win) | true |
| simdjson (ondemand) | 495.882 | 0.320273 | 5629.75ms | 461466 | 40 | 3.23166e+08 | 887487 | 0.135685 | 10.1141 | 48.0893 | 8.76579 | 0.0205369 | 0.0570664 | 3.94937e-05 | 2(Loss) | true |
