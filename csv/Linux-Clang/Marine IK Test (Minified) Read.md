
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 7399.84 | 0.109749 | 6247.92ms | 1834197 | 1280 | 8.61504e+07 | 236387 | 0.18634 | 0.688813 | 2.98138 | 0.221873 | 0.00666945 | 0.0377439 | 5.23944e-06 | 1(Win) | true |
| simdjson (stage-1) | 7032.97 | 0.0356012 | 6580.57ms | 1834197 | 1280 | 1.00359e+07 | 248718 | 0.0836657 | 0.730168 | 3.08886 | 0.152979 | 0.00441543 | 0.0375715 | 2.75538e-06 | 2(Loss) | true |
