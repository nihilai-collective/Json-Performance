
----
### Google Maps Response Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1236.36 | 0.0660605 | 5194.49ms | 4203059 | 40 | 1.83479e+08 | 3.24206e+06 | 0.053726 | 4.08088 | 17.8278 | 3.28515 | 0.0183688 | 0.0900238 | 0.00314366 | 1(Win) | true |
| simdjson (ondemand) | 993.949 | 0.111726 | 6371.97ms | 4203059 | 80 | 1.62407e+09 | 4.03275e+06 | 0.100106 | 5.09919 | 20.0034 | 3.47561 | 0.0267506 | 0.0890411 | 0.00303333 | 2(Loss) | true |
