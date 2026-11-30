
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17559.6 | 0.023299 | 1071.58ms | 65103 | 320 | 217.17 | 3535.8 | 0.073303 | 0.296713 | 1.60275 | 0.0909328 | 3.15366e-05 | 2.44804e-06 | 1.44003e-07 | 1(Win) | true |
| simdjson (stage-1) | 16104.4 | 0.0198947 | 1101.26ms | 65103 | 80 | 47.0627 | 3855.28 | 0.00778094 | 0.323293 | 1.50234 | 0.0631154 | 4.64648e-05 | 2.49604e-06 | 0 | 2(Loss) | true |
