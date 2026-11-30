
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3054.75 | 0.211535 | 2131.45ms | 56369 | 640 | 886902 | 17598.1 | 0.115123 | 0.809206 | 1(Win) | true |
| Jsonifier (two-stage) | 2415.76 | 0.126717 | 2576.2ms | 56369 | 2560 | 2.03554e+06 | 22252.9 | 0.104662 | 1.02353 | 2(Loss) | true |
| Glaze | 1921.94 | 0.101045 | 3134.29ms | 56369 | 2560 | 2.04487e+06 | 27970.5 | 0.0495676 | 1.28691 | 3(Loss) | true |
| simdjson (ondemand) | 886.334 | 0.0824701 | 6432.32ms | 56369 | 4890 | 1.22346e+07 | 60651.7 | 0.0795788 | 2.79189 | 4(Loss) | true |
