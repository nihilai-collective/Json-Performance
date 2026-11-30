
----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4917.41 | 0.0627574 | 8195.76ms | 6661989 | 320 | 2.10385e+08 | 1.29201e+06 | 0.18755 | 1.01647 | 3.18686 | 0.28278 | 0.00162218 | 0.0284582 | 8.16995e-05 | 1(Win) | true |
| Glaze | 3257.03 | 0.249971 | 6069.83ms | 6661897 | 80 | 1.90205e+09 | 1.95064e+06 | 0.000500475 | 1.52996 | 4.33453 | 0.464368 | 0.00373237 | 0.0633824 | 0.00249128 | 2(Loss) | true |
| simdjson (reflection) | 435.594 | 0.496205 | 10122.8ms | 6661989 | 30 | 1.57141e+11 | 1.45855e+07 | 0.58502 | 11.3946 | 36.3503 | 4.85761 | 0.0134104 | 0.254759 | 0.097022 | 3(Loss) | true |
