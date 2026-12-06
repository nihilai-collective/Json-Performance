
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3152.84 | 0.084123 | 1270.56ms | 18245 | 30 | 646.599 | 5518.77 | 0.0193243 | 1.64676 | 6.90869 | 1.21847 | 0.0011985 | 7.30794e-06 | 1.82698e-06 | 1(Win) | true |
| simdjson (ondemand) | 2589.33 | 0.0993864 | 1396.77ms | 18245 | 30 | 1338.1 | 6719.8 | 0.0778187 | 2.00202 | 8.19671 | 1.3675 | 0.00149447 | 7.30794e-06 | 0 | 2(Loss) | true |
