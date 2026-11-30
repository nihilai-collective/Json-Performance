
----
### Google Maps Response Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1238.35 | 0.0735384 | 5142.32ms | 4203058 | 80 | 4.53279e+08 | 3.23686e+06 | 0.0223299 | 4.08176 | 18.7706 | 3.65912 | 0.017947 | 0.0883812 | 0.00299745 | 1(Win) | true |
| simdjson (ondemand) | 788.094 | 0.0995095 | 8017.09ms | 4203058 | 40 | 1.02462e+09 | 5.08613e+06 | 0.0298791 | 6.41571 | 23.9326 | 5.10976 | 0.033905 | 0.10309 | 0.00670357 | 2(Loss) | true |
