
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17916.7 | 0.0125241 | 7515.32ms | 5373214 | 1280 | 1.64231e+06 | 286007 | 0.00574854 | 0.28204 | 1.36205 | 0.0692391 | 0.000954738 | 0.0195584 | 4.21419e-06 | 1(Win) | true |
| simdjson (stage-1) | 15824.6 | 0.0224698 | 8498.79ms | 5373214 | 1280 | 6.77656e+06 | 323818 | 0.163382 | 0.320401 | 1.59979 | 0.0578118 | 0.000917056 | 0.0195792 | 4.88287e-06 | 2(Loss) | true |
