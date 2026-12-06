
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 977.007 | 0.0985707 | 6308.12ms | 1834197 | 30 | 9.34359e+07 | 1.79039e+06 | 0.378811 | 2.53403 | 1(Win) | true |
| Jsonifier (two-stage) | 872.621 | 0.108084 | 6978.79ms | 1834197 | 160 | 7.5108e+08 | 2.00457e+06 | 0.996577 | 2.83713 | 2(Loss) | true |
| simdjson (reflection) | 768.833 | 0.0978109 | 7728.49ms | 1834197 | 80 | 3.9618e+08 | 2.27517e+06 | 0.0402654 | 3.22005 | 3(Loss) | true |
| Glaze | 731.831 | 0.132399 | 8420.98ms | 1834197 | 40 | 4.00588e+08 | 2.3902e+06 | 0.0809927 | 3.38297 | 4(Loss) | true |
| simdjson (ondemand) | 633.915 | 0.052166 | 9283.14ms | 1834197 | 80 | 1.65766e+08 | 2.7594e+06 | 0.135155 | 3.90546 | 5(Loss) | true |
