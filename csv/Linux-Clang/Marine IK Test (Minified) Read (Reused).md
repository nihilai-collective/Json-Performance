
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 918.05 | 0.28558 | 6776.93ms | 1834197 | 40 | 1.18433e+09 | 1.90537e+06 | 0.237532 | 2.69682 | 1(Win) | true |
| Jsonifier (two-stage) | 815.143 | 0.066376 | 7344.32ms | 1834197 | 80 | 1.62307e+08 | 2.14591e+06 | 0.754427 | 3.0373 | 2(Loss) | true |
| Glaze | 715.892 | 0.200846 | 8439ms | 1834197 | 30 | 7.22508e+08 | 2.44342e+06 | 0.221677 | 3.45839 | 3(Loss) | true |
| simdjson (ondemand) | 655.003 | 0.0596359 | 9095.91ms | 1834197 | 160 | 4.05828e+08 | 2.67056e+06 | 0.0309352 | 3.77988 | 4(Loss) | true |
