
----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1728.31 | 0.0616986 | 6766.18ms | 1922245 | 320 | 1.37049e+08 | 1.06069e+06 | 0.04787 | 2.91743 | 11.6751 | 1.31539 | 0.00404322 | 0.0578894 | 0.000159399 | 1(Win) | true |
| Glaze | 657.283 | 0.0765985 | 8273.07ms | 1833577 | 160 | 6.64437e+08 | 2.6604e+06 | 0.0375648 | 7.6589 | 16.0106 | 0.996384 | 0.0010427 | 0.0491213 | 0.000327863 | 2(Loss) | true |
