
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 475.851 | 0.126869 | 5885.09ms | 1834197 | 30 | 6.52499e+08 | 3.676e+06 | 0.514942 | 10.6048 | 54.5736 | 11.5107 | 0.0375716 | 0.314969 | 0.000485898 | 1(Win) | true |
| simdjson (ondemand) | 279.2 | 0.123262 | 9752.62ms | 1834197 | 30 | 1.78912e+09 | 6.26514e+06 | 0.064942 | 18.1416 | 101.957 | 20.4393 | 0.0423507 | 0.769128 | 0.00351887 | 2(Loss) | true |
