
----
### Stream Formats Large Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 19327.5 | 0.0586252 | 5107.42ms | 16197085 | 320 | 7.02489e+07 | 799209 | 0.00698122 | 0.261391 | 1.24636 | 0.0707846 | 7.97233e-05 | 0.0157399 | 0.0015146 | 1(Win) | true |
| simdjson (ondemand) | 14712.4 | 0.329138 | 6587ms | 16197085 | 30 | 3.58248e+08 | 1.04991e+06 | 0.148193 | 0.342117 | 1.41827 | 0.0987321 | 9.16235e-05 | 0.0157618 | 0.00245916 | 2(Loss) | true |
