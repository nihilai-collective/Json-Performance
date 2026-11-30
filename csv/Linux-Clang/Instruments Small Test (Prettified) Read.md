
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3540.57 | 0.188863 | 951.959ms | 7932 | 30 | 488.464 | 2136.53 | 0.0374579 | 1.45566 | 6.13654 | 1.2355 | 0.000760632 | 2.52143e-05 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2890.89 | 0.133692 | 998.048ms | 7932 | 4890 | 59843.8 | 2616.68 | 0.343287 | 1.77195 | 7.42915 | 1.20852 | 0.000669752 | 3.23816e-05 | 8.48212e-06 | 2(Loss) | true |
| Glaze | 2341.26 | 0.234444 | 1065.65ms | 7932 | 2560 | 146887 | 3230.97 | 0.0100357 | 2.17521 | 8.94932 | 1.66843 | 0.00160495 | 3.65903e-05 | 1.34936e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1057.58 | 0.172705 | 1457.86ms | 7932 | 2560 | 390650 | 7152.69 | 0.228809 | 4.7157 | 19.1102 | 2.68444 | 0.00170404 | 6.37745e-05 | 2.07329e-05 | 4(Loss) | true |
