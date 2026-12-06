
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2319.39 | 0.257284 | 5216.83ms | 7351818 | 80 | 4.83905e+09 | 3.02289e+06 | 0.0915402 | 1(Win) | true |
| Jsonifier | 2260.3 | 0.147983 | 5273.29ms | 7351818 | 80 | 1.68565e+09 | 3.1019e+06 | 0.192461 | 2(Loss) | true |
| Glaze | 1666.84 | 0.0751802 | 6955.79ms | 7351818 | 30 | 3.00006e+08 | 4.20631e+06 | 0.421065 | 3(Loss) | true |
| simdjson (ondemand) | 1600.61 | 0.371873 | 7166.62ms | 7351818 | 40 | 1.06137e+10 | 4.38034e+06 | 0.0479894 | 4(Loss) | true |
