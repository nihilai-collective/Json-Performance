
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 865.691 | 0.14484 | 7079.98ms | 1834197 | 160 | 1.37045e+09 | 2.02061e+06 | 0.174676 | 2.85974 | 1(Win) | true |
| Jsonifier (two-stage) | 784.751 | 0.170694 | 7847.43ms | 1834197 | 40 | 5.79058e+08 | 2.22902e+06 | 0.757492 | 3.15452 | 2(Loss) | true |
| Glaze | 666.721 | 0.26755 | 9304.18ms | 1834197 | 30 | 1.47821e+09 | 2.62363e+06 | 0.548188 | 3.71307 | 3(Loss) | true |
| simdjson (ondemand) | 620.913 | 0.186407 | 10087.5ms | 1834197 | 30 | 8.27324e+08 | 2.81718e+06 | 1.42209 | 3.98688 | 4(Loss) | true |
