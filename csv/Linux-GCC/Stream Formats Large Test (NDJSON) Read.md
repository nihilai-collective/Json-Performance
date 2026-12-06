
----
### Stream Formats Large Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Large%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 20381.4 | 0.0545723 | 9745.28ms | 16197086 | 320 | 5.47397e+07 | 757885 | 0.175451 | 0.248494 | 1.24657 | 0.0698298 | 6.01578e-05 | 0.0157082 | 0.000157925 | 1(Win) | true |
| simdjson (ondemand) | 17963 | 0.247103 | 5775.4ms | 16197086 | 30 | 1.35455e+08 | 859920 | 0.205291 | 0.280663 | 1.33579 | 0.0730571 | 8.09631e-05 | 0.0157236 | 0.000161315 | 2(Loss) | true |
