
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1422.68 | 0.581495 | 5923.25ms | 728486 | 640 | 5.16064e+09 | 488332 | 1.93974 | 1(Win) | true |
| Jsonifier (two-stage) | 1228.98 | 0.509883 | 6881.45ms | 728486 | 320 | 2.65855e+09 | 565297 | 0.19917 | 2(Loss) | true |
| Glaze | 1204.37 | 0.0703186 | 7877.43ms | 728486 | 640 | 1.05303e+08 | 576847 | 0.0849655 | 3(Loss) | true |
| simdjson (ondemand) | 984.134 | 0.131638 | 9072.08ms | 728486 | 640 | 5.52683e+08 | 705939 | 0.683642 | 4(Loss) | true |
