
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2031.47 | 0.156475 | 9154.98ms | 5373214 | 30 | 4.67369e+08 | 2.52245e+06 | 0.105546 | 1.21869 | 1(Win) | true |
| Jsonifier | 1986.06 | 0.0889254 | 9377.28ms | 5373214 | 160 | 8.42282e+08 | 2.58014e+06 | 0.462605 | 1.24656 | 2(Loss) | true |
| simdjson (ondemand) | 1896.15 | 0.132262 | 9763.69ms | 5373214 | 40 | 5.11037e+08 | 2.70247e+06 | 0.0461766 | 1.3056 | 3(Loss) | true |
| Glaze | 1707.05 | 0.15162 | 5246.61ms | 5373214 | 40 | 8.28602e+08 | 3.00184e+06 | 1.08788 | 1.45025 | 4(Loss) | true |
