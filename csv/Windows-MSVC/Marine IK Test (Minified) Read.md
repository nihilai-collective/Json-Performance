
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 733.588 | 0.162357 | 7424.57ms | 1834197 | 160 | 2.39802e+09 | 2.38448e+06 | 0.43005 | 4.14285 | 1(Win) | true |
| Jsonifier (two-stage) | 629.767 | 0.118093 | 8648.3ms | 1834197 | 30 | 3.22774e+08 | 2.77758e+06 | 0.00743999 | 4.82577 | 2(Loss) | true |
| simdjson (ondemand) | 361.232 | 0.402292 | 7251.97ms | 1834197 | 80 | 3.03594e+10 | 4.84239e+06 | 0.138993 | 8.41372 | 3(Loss) | true |
| Glaze | 321.318 | 0.091675 | 8222.04ms | 1834197 | 40 | 9.96284e+08 | 5.44391e+06 | 0.61564 | 9.45903 | 4(Loss) | true |
