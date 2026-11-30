
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1025.05 | 0.128719 | 843.813ms | 1313 | 2560 | 6329.44 | 1221.57 | 0.236358 | 5.15767 | 27.7113 | 5.50647 | 0.000827958 | 0.000400443 | 0.000204386 | 1(Win) | true |
| simdjson (ondemand) | 406.326 | 0.0448004 | 1024.87ms | 1313 | 30 | 57.1828 | 3081.7 | 0.00757101 | 12.6091 | 53.754 | 10.6101 | 0.00152323 | 7.61615e-05 | 0 | 2(Loss) | true |
