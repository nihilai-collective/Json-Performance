
----
### Stream Formats Large Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 19094.1 | 0.176309 | 5180.84ms | 16197085 | 40 | 8.13739e+07 | 808980 | 0.172637 | 0.264786 | 1.2466 | 0.0707847 | 7.5299e-05 | 0.0157191 | 0.00155884 | 1(Win) | true |
| simdjson (ondemand) | 14846.7 | 0.119674 | 6621.74ms | 16197085 | 320 | 4.96092e+08 | 1.04042e+06 | 0.0512651 | 0.340074 | 1.41825 | 0.0987277 | 8.81355e-05 | 0.0157467 | 0.00227298 | 2(Loss) | true |
