
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 823.568 | 0.197387 | 7509.01ms | 1834197 | 160 | 2.81222e+09 | 2.12396e+06 | 0.228637 | 3.00604 | 1(Win) | true |
| Jsonifier (two-stage) | 766.812 | 0.0749655 | 7964.91ms | 1834197 | 160 | 4.67904e+08 | 2.28117e+06 | 0.873724 | 3.22848 | 2(Loss) | true |
| Glaze | 677.133 | 0.14058 | 9117.4ms | 1834197 | 80 | 1.05507e+09 | 2.58328e+06 | 1.27664 | 3.65618 | 3(Loss) | true |
| simdjson (ondemand) | 606.58 | 0.175281 | 10124.7ms | 1834197 | 160 | 4.08794e+09 | 2.88375e+06 | 0.695792 | 4.08115 | 4(Loss) | true |
