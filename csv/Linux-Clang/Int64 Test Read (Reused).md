
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 784.073 | 0.0445915 | 877.196ms | 1313 | 320 | 162.282 | 1597.01 | 0.198804 | 6.73752 | 34.5727 | 6.5019 | 0.000797315 | 8.09216e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 383.193 | 0.023669 | 1041.6ms | 1313 | 4890 | 2925.25 | 3267.74 | 0.0178196 | 13.6151 | 55.3801 | 10.7395 | 0.00192553 | 0.000175218 | 7.13332e-05 | 2(Loss) | true |
