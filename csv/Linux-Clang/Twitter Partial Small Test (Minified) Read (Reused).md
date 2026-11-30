
----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 7427.57 | 0.163853 | 40.7701ms | 2889 | 80 | 29.553 | 370.938 | 0.260153 | 0.308645 | 1(Win) | true |
| Jsonifier | 7258.55 | 0.228719 | 41.8506ms | 2889 | 40 | 30.1481 | 379.575 | 0.0812972 | 0.316987 | 2(Loss) | true |
| simdjson (ondemand) | 6267.53 | 0.35369 | 47.3114ms | 2889 | 160 | 386.784 | 439.594 | 0.0696181 | 0.369423 | 3(Loss) | true |
| Glaze | 3222.42 | 0.18041 | 89.7987ms | 2889 | 30 | 71.3793 | 855 | 0.117096 | 0.74336 | 4(Loss) | true |
