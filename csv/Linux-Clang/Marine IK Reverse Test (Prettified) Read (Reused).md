
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2650.74 | 0.381113 | 9310.93ms | 7351818 | 160 | 1.62586e+10 | 2.64501e+06 | 0.660169 | 0.933922 | 1(Win) | true |
| Jsonifier | 2569.05 | 0.181823 | 9318.68ms | 7351818 | 80 | 1.96984e+09 | 2.72911e+06 | 0.830945 | 0.963664 | 2(Loss) | true |
| simdjson (ondemand) | 2160.63 | 0.217161 | 5487.29ms | 7351818 | 80 | 3.97265e+09 | 3.24499e+06 | 0.864153 | 1.14578 | 3(Loss) | true |
| Glaze | 1998.55 | 0.16868 | 5946.19ms | 7351818 | 40 | 1.4007e+09 | 3.50816e+06 | 2.80299e-05 | 1.23869 | 4(Loss) | true |
