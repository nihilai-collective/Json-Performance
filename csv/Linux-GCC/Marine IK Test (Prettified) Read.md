
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14009.3 | 0.0783935 | 6475.15ms | 7351818 | 640 | 9.85137e+07 | 500470 | 0.35148 | 0.363274 | 1.54566 | 0.0821145 | 0.0025152 | 0.0211366 | 0.000182484 | 1(Win) | true |
| simdjson (stage-1) | 13879.6 | 0.0734467 | 6535.77ms | 7351818 | 320 | 4.40487e+07 | 505149 | 0.0524323 | 0.36841 | 1.7809 | 0.0660418 | 0.00102908 | 0.0211891 | 0.000176564 | 2(Loss) | true |
