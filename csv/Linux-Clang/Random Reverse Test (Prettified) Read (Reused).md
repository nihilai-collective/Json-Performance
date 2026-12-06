
----
### Random Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1397.69 | 0.10451 | 7214.97ms | 728486 | 80 | 2.15888e+07 | 497061 | 0.00481055 | 3.62257 | 16.8221 | 3.29323 | 0.00640536 | 0.0197184 | 1.31094e-05 | 1(Win) | true |
| simdjson (ondemand) | 854.978 | 0.314415 | 5555.34ms | 728486 | 40 | 2.61095e+08 | 812581 | 0.169772 | 5.87272 | 28.2755 | 4.97162 | 0.0122366 | 0.028712 | 1.79825e-05 | 2(Loss) | true |
