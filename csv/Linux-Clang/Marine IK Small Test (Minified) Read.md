
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 705.924 | 0.0460362 | 1354.52ms | 4604 | 1280 | 10494.6 | 6219.81 | 0.050708 | 7.26299 | 30.6018 | 6.11467 | 0.00640493 | 6.19366e-05 | 2.0193e-05 | 1(Win) | true |
| simdjson (ondemand) | 537.773 | 0.0910458 | 1548.45ms | 4604 | 640 | 35364.9 | 8164.63 | 0.0373423 | 9.5387 | 39.3853 | 7.16508 | 0.0104199 | 7.4324e-05 | 2.85078e-05 | 2(Loss) | true |
