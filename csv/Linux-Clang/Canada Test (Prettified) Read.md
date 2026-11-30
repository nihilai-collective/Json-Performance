
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1733.07 | 0.120004 | 9260.44ms | 5373214 | 80 | 1.0072e+09 | 2.95677e+06 | 0.205924 | 1.42853 | 1(Win) | true |
| Jsonifier | 1654.53 | 0.132649 | 9530.68ms | 5373214 | 40 | 6.75122e+08 | 3.09712e+06 | 0.518931 | 1.49624 | 2(Loss) | true |
| simdjson (ondemand) | 1634.75 | 0.0605254 | 9829.13ms | 5373214 | 160 | 5.75916e+08 | 3.1346e+06 | 1.27789 | 1.51445 | 3(Loss) | true |
| Glaze | 1438.54 | 0.13888 | 5333.52ms | 5373214 | 80 | 1.95792e+09 | 3.56215e+06 | 0.651825 | 1.72096 | 4(Loss) | true |
