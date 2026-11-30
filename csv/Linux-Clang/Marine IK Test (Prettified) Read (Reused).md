
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2856.31 | 0.165821 | 8321.21ms | 7351818 | 40 | 6.627e+08 | 2.45465e+06 | 0.0325816 | 1.73775 | 7.73165 | 1.37734 | 0.00957953 | 0.0542801 | 0.000978363 | 1(Win) | true |
| Jsonifier | 2564.9 | 0.0751655 | 9228.7ms | 7351818 | 160 | 6.75468e+08 | 2.73353e+06 | 0.0673181 | 1.95932 | 8.07583 | 1.72687 | 0.00631348 | 0.0269254 | 0.00114767 | 2(Loss) | true |
| simdjson (ondemand) | 2329.23 | 0.16652 | 10142.6ms | 7351818 | 40 | 1.00498e+09 | 3.01011e+06 | 0.092597 | 2.14912 | 9.34412 | 1.41869 | 0.00876012 | 0.0535354 | 0.00282949 | 3(Loss) | true |
| Glaze | 2286.87 | 0.0817772 | 10300.3ms | 7351818 | 160 | 1.00575e+09 | 3.06587e+06 | 0.754425 | 2.18503 | 10.2822 | 2.06814 | 0.00883613 | 0.0273444 | 0.000360971 | 4(Loss) | true |
