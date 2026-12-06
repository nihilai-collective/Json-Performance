
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1022.26 | 0.105776 | 6037.01ms | 1834197 | 80 | 2.62075e+08 | 1.71113e+06 | 0.175595 | 2.42184 | 1(Win) | true |
| Jsonifier (two-stage) | 859.529 | 0.132563 | 7004.05ms | 1834197 | 30 | 2.1834e+08 | 2.0351e+06 | 2.22988 | 2.88037 | 2(Loss) | true |
| simdjson (reflection) | 785.429 | 0.0619556 | 7556.84ms | 1834197 | 80 | 1.5231e+08 | 2.2271e+06 | 0.0771721 | 3.15213 | 3(Loss) | true |
| Glaze | 726.14 | 0.39895 | 8237.29ms | 1834197 | 30 | 2.77083e+09 | 2.40894e+06 | 0.012159 | 3.40944 | 4(Loss) | true |
| simdjson (ondemand) | 634.891 | 0.0397383 | 9301.37ms | 1834197 | 80 | 9.58963e+07 | 2.75516e+06 | 0.463357 | 3.89938 | 5(Loss) | true |
