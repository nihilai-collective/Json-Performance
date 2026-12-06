
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 672.233 | 0.0504315 | 849.934ms | 905 | 1280 | 536.627 | 1283.89 | 0.244239 | 7.81912 | 36.9039 | 6.58011 | 0.00554644 | 0.000126899 | 6.04282e-06 | 1(Win) | true |
| simdjson (ondemand) | 506.259 | 0.0744853 | 894.959ms | 905 | 320 | 515.992 | 1704.81 | 0.0717236 | 10.3025 | 49.8851 | 9.69613 | 0.0410566 | 0.000183011 | 1.03591e-05 | 2(Loss) | true |
