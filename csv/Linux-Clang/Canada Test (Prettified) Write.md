
----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4084.28 | 0.0843694 | 9805.41ms | 6661989 | 320 | 5.51184e+08 | 1.55556e+06 | 0.025399 | 1.22832 | 3.78859 | 0.377347 | 0.00154279 | 0.0285022 | 0.00171395 | 1(Win) | true |
| Glaze | 3250.45 | 0.239638 | 6126.33ms | 6661897 | 40 | 8.7757e+08 | 1.95459e+06 | 0.0538 | 1.54774 | 4.23034 | 0.469323 | 8.02924e-05 | 0.0630119 | 0.0033761 | 2(Loss) | true |
