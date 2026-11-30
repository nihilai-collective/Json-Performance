
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2429.58 | 0.0848857 | 9944.82ms | 7351818 | 40 | 2.40025e+08 | 2.88578e+06 | 0.41998 | 1.2509 | 1(Win) | true |
| Jsonifier | 2231.65 | 0.108597 | 5159.27ms | 7351818 | 40 | 4.65623e+08 | 3.14173e+06 | 0.00559701 | 1.36186 | 2(Loss) | true |
| Glaze | 1173.39 | 0.366875 | 9400.45ms | 7351818 | 30 | 1.44167e+10 | 5.97522e+06 | 0.0383103 | 2.59021 | 3(Loss) | true |
| simdjson (ondemand) | 715.631 | 0.397506 | 6894.58ms | 7351818 | 30 | 4.55009e+10 | 9.79728e+06 | 1.31002 | 4.24691 | 4(Loss) | true |
