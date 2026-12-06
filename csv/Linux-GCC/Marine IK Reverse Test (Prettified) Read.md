
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2729.86 | 0.165922 | 8016.83ms | 7351818 | 30 | 5.44799e+08 | 2.56835e+06 | 0.574842 | 0.906852 | 1(Win) | true |
| Jsonifier | 2691.37 | 0.105204 | 8240.42ms | 7351818 | 160 | 1.20179e+09 | 2.60508e+06 | 0.179536 | 0.919875 | 2(Loss) | true |
| simdjson (reflection) | 2381.99 | 0.0886218 | 9067.79ms | 7351818 | 30 | 2.04132e+08 | 2.94343e+06 | 0.660573 | 1.03933 | 3(Loss) | true |
| simdjson (ondemand) | 2054.3 | 0.113273 | 5128.26ms | 7351818 | 30 | 4.48373e+08 | 3.41296e+06 | 0.142546 | 1.20507 | 4(Loss) | true |
| Glaze | 2007.17 | 0.191609 | 5257.03ms | 7351818 | 80 | 3.5838e+09 | 3.4931e+06 | 1.40289 | 1.23345 | 5(Loss) | true |
