
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4006.06 | 0.0414732 | 7201.31ms | 1151920 | 1280 | 1.6556e+07 | 274224 | 0.19855 | 1.25183 | 5.90365 | 1.12915 | 0.00445548 | 0.0183151 | 5.85008e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 3703.14 | 0.0448951 | 7803.19ms | 1151920 | 1280 | 2.27046e+07 | 296656 | 0.205823 | 1.35941 | 6.01296 | 0.970625 | 0.00651866 | 0.0551589 | 0.000123136 | 2(Loss) | true |
| simdjson (reflection) | 3034.56 | 0.0891644 | 9476.92ms | 1151920 | 320 | 3.33416e+07 | 362015 | 0.101045 | 1.65733 | 6.7427 | 1.07182 | 0.00746478 | 0.0443034 | 9.48037e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2971.41 | 0.059628 | 9611.87ms | 1151920 | 640 | 3.11029e+07 | 369709 | 0.00772288 | 1.68709 | 6.91579 | 1.09416 | 0.0071957 | 0.0473797 | 6.6419e-05 | 4(Loss) | true |
| Glaze | 2573.29 | 0.0282441 | 5531.27ms | 1151920 | 640 | 9.30466e+06 | 426907 | 0.321901 | 1.96305 | 8.47623 | 1.61239 | 0.00725833 | 0.0152166 | 0.000115828 | 5(Loss) | true |
