
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2193.58 | 0.1956 | 218.981ms | 4215 | 30 | 385.431 | 1832.5 | 0.0490891 | 1.11235 | 1(Win) | true |
| Glaze | 1275.92 | 0.195221 | 358.422ms | 4215 | 30 | 1134.81 | 3150.47 | 0.0561078 | 1.92492 | 2(Loss) | true |
| simdjson (reflection) | 1245.33 | 0.092147 | 359.255ms | 4215 | 40 | 353.874 | 3227.85 | 0.328954 | 1.9723 | 3(Loss) | true |
| simdjson (ondemand) | 865.679 | 0.126491 | 507.309ms | 4215 | 40 | 1379.95 | 4643.45 | 0.119381 | 2.84558 | 4(Loss) | true |
