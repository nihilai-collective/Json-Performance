
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17412.1 | 0.0285903 | 1074.39ms | 65103 | 4890 | 5082.17 | 3565.75 | 0.0895321 | 0.298299 | 1.54139 | 0.0770779 | 3.13582e-05 | 3.08148e-06 | 6.06244e-07 | 1(Win) | true |
| simdjson (stage-1) | 16437.4 | 0.0295099 | 1094.49ms | 65103 | 80 | 99.3948 | 3777.19 | 0.0829955 | 0.31683 | 1.68504 | 0.0622398 | 3.07206e-05 | 3.64807e-06 | 0 | 2(Loss) | true |
