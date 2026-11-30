
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2606.82 | 0.0366777 | 7644.52ms | 676745 | 1280 | 1.05547e+07 | 247579 | 0.0977061 | 1.9353 | 9.2862 | 1.67161 | 0.00469845 | 0.0121696 | 2.49806e-05 | 1(Win) | true |
| simdjson (ondemand) | 1956.18 | 0.05009 | 9769.96ms | 676745 | 640 | 1.74789e+07 | 329926 | 0.0252711 | 2.5856 | 10.8928 | 1.91561 | 0.00749367 | 0.0227117 | 1.03875e-05 | 2(Loss) | true |
