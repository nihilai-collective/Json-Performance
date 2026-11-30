
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 788.168 | 0.143025 | 7649.13ms | 1834197 | 30 | 3.02275e+08 | 2.21936e+06 | 0.0822175 | 6.38954 | 28.1382 | 5.3605 | 0.0371631 | 0.112516 | 0.00351645 | 1(Win) | true |
| simdjson (ondemand) | 645.991 | 0.0386182 | 9143.54ms | 1834197 | 160 | 1.74962e+08 | 2.70782e+06 | 0.0652905 | 7.81203 | 33.8651 | 5.58662 | 0.0386506 | 0.118552 | 0.00358386 | 2(Loss) | true |
