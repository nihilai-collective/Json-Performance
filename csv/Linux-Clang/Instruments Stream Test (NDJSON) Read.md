
----
### Instruments Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1673.62 | 0.0522185 | 7782.45ms | 4197496 | 80 | 1.24797e+08 | 2.39185e+06 | 0.032256 | 3.01725 | 15.4523 | 2.85223 | 0.000479176 | 0.0816743 | 0.00712752 | 1(Win) | true |
| simdjson (ondemand) | 1454.78 | 0.0586882 | 8894.71ms | 4197496 | 80 | 2.08629e+08 | 2.75164e+06 | 0.175124 | 3.46182 | 18.3912 | 2.69859 | 0.00471189 | 0.0810243 | 0.00197626 | 2(Loss) | true |
