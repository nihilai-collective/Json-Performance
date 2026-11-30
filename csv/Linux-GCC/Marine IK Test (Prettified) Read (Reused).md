
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 2799.62 | 0.117969 | 8724.86ms | 7351818 | 160 | 1.39651e+09 | 2.50435e+06 | 2.94963 | 0.884261 | -(Win) | false |
| Jsonifier (two-stage) | 2709.15 | 0.197804 | 9179.34ms | 7351818 | 40 | 1.04822e+09 | 2.58798e+06 | 0.131822 | 0.913794 | 2(Loss) | true |
| simdjson (reflection) | 2474.06 | 0.205964 | 9499.09ms | 7351818 | 80 | 2.72549e+09 | 2.8339e+06 | 0.415594 | 1.00067 | 3(Loss) | true |
| simdjson (ondemand) | 2099.22 | 0.116991 | 5530.68ms | 7351818 | 80 | 1.22143e+09 | 3.33993e+06 | 1.00778 | 1.17932 | 4(Loss) | true |
| Glaze | 2034.01 | 0.126157 | 5712.84ms | 7351818 | 30 | 5.67314e+08 | 3.447e+06 | 0.583218 | 1.21712 | 5(Loss) | true |
