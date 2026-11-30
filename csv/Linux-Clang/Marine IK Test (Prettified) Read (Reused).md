
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2670 | 0.320671 | 9383.28ms | 7351818 | 30 | 2.12719e+09 | 2.62593e+06 | 1.09396 | 0.927158 | 1(Win) | true |
| Jsonifier | 2550.41 | 0.424402 | 9652.07ms | 7351818 | 80 | 1.08897e+10 | 2.74907e+06 | 0.799715 | 0.970605 | 2(Loss) | true |
| simdjson (ondemand) | 2174.58 | 0.102449 | 5554.39ms | 7351818 | 80 | 8.72858e+08 | 3.22419e+06 | 0.165498 | 1.13843 | 3(Loss) | true |
| Glaze | 2012.09 | 0.145799 | 5927.69ms | 7351818 | 80 | 2.06488e+09 | 3.48456e+06 | 0.260263 | 1.23038 | 4(Loss) | true |
