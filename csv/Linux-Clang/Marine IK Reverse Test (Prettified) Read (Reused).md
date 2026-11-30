
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1551.4 | 0.150169 | 7123.81ms | 7351818 | 80 | 3.68464e+09 | 4.51931e+06 | 0.844302 | 3.23863 | 14.4325 | 2.92141 | 0.00987099 | 0.179292 | 0.00127968 | 1(Win) | true |
| simdjson (ondemand) | 925.068 | 0.137953 | 5432.74ms | 7351818 | 40 | 4.37285e+09 | 7.57916e+06 | 2.23938 | 5.46018 | 26.3413 | 5.13936 | 0.0103887 | 0.430719 | 0.00441153 | 2(Loss) | true |
