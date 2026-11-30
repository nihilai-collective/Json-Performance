
----
### Apache Builds Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1659.68 | 0.0878015 | 912.429ms | 3370 | 1280 | 3700.18 | 1936.44 | 0.0412958 | 3.16941 | 13.0353 | 2.52671 | 0.00141645 | 9.45846e-05 | 4.26558e-05 | 1(Win) | true |
| simdjson (ondemand) | 886.152 | 0.0274124 | 1082.02ms | 3370 | 2560 | 2530.32 | 3626.78 | 0.0119431 | 5.87693 | 23.0496 | 4.61424 | 0.00985302 | 3.73238e-05 | 4.40467e-06 | 2(Loss) | true |
