
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 725.943 | 0.0749236 | 7497.75ms | 1834197 | 80 | 2.60744e+08 | 2.40959e+06 | 0.0046541 | 6.96678 | 28.9294 | 5.68511 | 0.0409861 | 0.130687 | 0.000261211 | 1(Win) | true |
| simdjson (ondemand) | 600.656 | 0.158445 | 9112.67ms | 1834197 | 30 | 6.38734e+08 | 2.9122e+06 | 0.435983 | 8.40482 | 34.2685 | 6.14283 | 0.0438324 | 0.140128 | 0.000514667 | 2(Loss) | true |
